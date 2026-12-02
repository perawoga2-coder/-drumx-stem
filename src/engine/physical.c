/*
 * physical.c — Engine 4: PHYSICAL modeling (modal synthesis)
 * MPL-2.0
 *
 * Simulates resonant bodies (wood, metal, membrane) using
 * additive modal synthesis: N decaying sinusoids excited
 * by a noise burst (the "strike").
 *
 * Params:
 *   tone    = SIZE (scales all mode frequencies)
 *   decay   = DAMPING (ring time)
 *   snap    = STRIKE (mallet hardness — exciter spectrum)
 *   noise   = (unused)
 *   filter  = BRIGHTNESS (spectral tilt)
 *   drive   = (unused)
 *   param_a = MATERIAL (wood → metal → glass)
 *   param_b = POSITION (strike position, shifts mode amps)
 */

#include "physical.h"

#define NUM_MODES       6       /* resonant modes per voice */
#define PHASE_MAX       0xFFFFFFFF
#define HZ_TO_INC(hz)  ((uint32_t)((float)(hz) / DX_SAMPLE_RATE * PHASE_MAX))

/* ── Mode ratios for different materials ─────────── */
static const float wood_ratios[NUM_MODES]  = { 1.0f, 2.76f, 5.40f, 8.93f, 13.34f, 18.64f };
static const float metal_ratios[NUM_MODES] = { 1.0f, 2.0f,  3.0f,  4.0f,  5.0f,   6.0f   };
static const float glass_ratios[NUM_MODES] = { 1.0f, 2.32f, 4.52f, 7.56f, 11.42f, 16.1f  };

/* ── Per-mode state (packed into voice_t arrays isn't enough,
 *    so we use a static struct for the active physical voice) ── */
typedef struct {
    uint32_t phase[NUM_MODES];
    uint32_t phase_inc[NUM_MODES];
    int32_t  amplitude[NUM_MODES];
    int32_t  decay_rate[NUM_MODES];
} modal_state_t;

static modal_state_t g_modal; /* one physical voice at a time */

/* ── Sine (fast) ─────────────────────────────────── */
static inline int32_t phys_sine(uint32_t phase)
{
    int32_t x = (int32_t)(phase >> 1);
    int32_t s = (x >> 16) - 16384;
    int32_t abs_s = s < 0 ? -s : s;
    int32_t y = (4 * s * (16384 - abs_s)) >> 14;
    return y; /* ±~32767 */
}

/* ── Trigger ─────────────────────────────────────── */
static void phys_trigger(voice_t *v, uint8_t voice_type,
                          uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    v->tick = 0;
    v->env_level = velocity * 256;

    /* Base frequency from SIZE param */
    float base_hz;
    switch (voice_type) {
        case DX_PHYS_WOOD:      base_hz = 200.0f; break;
        case DX_PHYS_COWBELL:   base_hz = 540.0f; break;
        case DX_PHYS_TABLA:     base_hz = 150.0f; break;
        case DX_PHYS_DJEMBE:    base_hz = 100.0f; break;
        case DX_PHYS_METALPERC: base_hz = 350.0f; break;
        case DX_PHYS_BELL:      base_hz = 600.0f; break;
        default:                base_hz = 200.0f; break;
    }

    /* Scale by SIZE (tone param) */
    float size_scale = 0.5f + (params->tone * 1.5f / 4096.0f);
    base_hz *= size_scale;

    /* Select material ratios: interpolate wood → metal → glass */
    const float *ratios;
    int32_t mat = params->param_a;
    if (mat < 1365) ratios = wood_ratios;
    else if (mat < 2730) ratios = metal_ratios;
    else ratios = glass_ratios;

    /* BRIGHTNESS controls amplitude rolloff per mode */
    float bright = 0.3f + (params->filter * 0.7f / 4096.0f);

    /* DAMPING controls per-mode decay */
    float damp_base = 0.9990f + (params->decay * 0.001f / 4096.0f);

    /* POSITION shifts which modes are louder */
    float pos = params->param_b * 1.0f / 4096.0f;

    for (int m = 0; m < NUM_MODES; m++) {
        g_modal.phase[m] = 0;
        g_modal.phase_inc[m] = HZ_TO_INC(base_hz * ratios[m]);

        /* Amplitude: higher modes decay faster unless bright */
        float amp = 1.0f / (1.0f + m * (1.0f - bright) * 2.0f);
        /* Position modulates odd/even modes */
        if (m % 2 == 0) amp *= (1.0f - pos * 0.5f);
        else amp *= (0.5f + pos * 0.5f);

        g_modal.amplitude[m] = (int32_t)(amp * velocity * 128);

        /* Decay: higher modes damp faster */
        float mode_damp = damp_base - m * 0.00005f;
        if (mode_damp < 0.99f) mode_damp = 0.99f;
        g_modal.decay_rate[m] = (int32_t)(mode_damp * 4096.0f);
    }

    /* Exciter noise state */
    v->noise_state = 11111 + velocity;
}

/* ── Render ───────────────────────────────────────── */
static void phys_render(voice_t *v, audio_block_t *out)
{
    /* Strike duration from SNAP param */
    int strike_len = 10 + (v->params.snap * 80 / 4096); /* 10-90 samples */

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        int32_t sum = 0;

        /* Exciter: short noise burst */
        int32_t exciter = 0;
        if ((int)v->tick < strike_len) {
            int32_t s = v->noise_state;
            int32_t bit = ((s >> 0) ^ (s >> 2) ^ (s >> 3) ^ (s >> 5)) & 1;
            s = (s >> 1) | (bit << 15);
            v->noise_state = s;
            exciter = (int16_t)(s - 16384);
            exciter = exciter * (strike_len - (int)v->tick) / strike_len;
        }

        /* Sum all modes */
        bool any_active = false;
        for (int m = 0; m < NUM_MODES; m++) {
            if (g_modal.amplitude[m] < 4) continue;
            any_active = true;

            g_modal.phase[m] += g_modal.phase_inc[m];
            int32_t mode_out = phys_sine(g_modal.phase[m]);
            mode_out = (mode_out * g_modal.amplitude[m]) >> 15;

            /* Add exciter energy to first few modes */
            if (m < 3 && exciter != 0) {
                mode_out += (exciter * (3 - m)) >> 2;
            }

            sum += mode_out;

            /* Decay this mode */
            g_modal.amplitude[m] = (g_modal.amplitude[m]
                                   * g_modal.decay_rate[m]) >> 12;
        }

        /* Scale and output */
        sum = sum / 3; /* avoid clipping from mode sum */
        if (sum > 32767) sum = 32767;
        if (sum < -32767) sum = -32767;
        out->buf[i] = (sample_t)sum;

        v->tick++;
        if (!any_active) { v->active = false; break; }
    }
}

static void phys_init(void) {
    memset(&g_modal, 0, sizeof(g_modal));
}

static const char* phys_param_name(uint8_t vt, uint8_t idx)
{
    static const char *names[] = {
        "SIZE", "DAMPING", "STRIKE", "—", "BRIGHT", "—", "MATERIAL", "POSITION"
    };
    return (idx < 8) ? names[idx] : "";
}

const engine_t engine_physical = {
    .name       = "PHYSICAL",
    .id         = DX_ENGINE_PHYSICAL,
    .num_types  = DX_PHYS_NUM_TYPES,
    .init       = phys_init,
    .trigger    = phys_trigger,
    .render     = phys_render,
    .param_name = phys_param_name,
};
