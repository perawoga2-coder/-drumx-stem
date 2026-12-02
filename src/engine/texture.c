/*
 * texture.c — Engine 6: TEXTURE synthesis (ambient/drone)
 * MPL-2.0
 *
 * Generates evolving ambient textures for track 7.
 * Uses granular-style synthesis with multiple overlapping
 * "grains" (short windowed sine/noise segments).
 *
 * Params:
 *   tone    = PITCH (base frequency)
 *   decay   = long envelope (how long it sustains)
 *   snap    = (unused)
 *   noise   = DENSITY (grains per second: sparse → dense)
 *   filter  = CHARACTER (clean → granular → feedback)
 *   drive   = (unused)
 *   param_a = SPREAD (stereo width, stored but mono output here)
 *   param_b = MOVEMENT (LFO depth → pitch/filter modulation)
 */

#include "texture.h"

#define NUM_GRAINS      6
#define PHASE_MAX       0xFFFFFFFF
#define HZ_TO_INC(hz)  ((uint32_t)((float)(hz) / DX_SAMPLE_RATE * PHASE_MAX))

/* ── Grain state ─────────────────────────────────── */
typedef struct {
    uint32_t phase;
    uint32_t phase_inc;
    int32_t  amplitude;
    int32_t  window_pos;    /* 0 to window_len */
    int32_t  window_len;
    bool     active;
} grain_t;

static grain_t g_grains[NUM_GRAINS];
static uint32_t g_lfo_phase;
static int32_t  g_noise_state;

/* ── Sine ────────────────────────────────────────── */
static inline int32_t tex_sine(uint32_t phase)
{
    int32_t x = (int32_t)(phase >> 1);
    int32_t s = (x >> 16) - 16384;
    int32_t abs_s = s < 0 ? -s : s;
    return (4 * s * (16384 - abs_s)) >> 14;
}

/* ── Simple pseudo-random ────────────────────────── */
static inline int32_t tex_rand(void)
{
    int32_t s = g_noise_state;
    int32_t bit = ((s >> 0) ^ (s >> 2) ^ (s >> 3) ^ (s >> 5)) & 1;
    s = (s >> 1) | (bit << 15);
    g_noise_state = s;
    return s;
}

/* ── Hann window ─────────────────────────────────── */
static inline int32_t hann_window(int32_t pos, int32_t len)
{
    if (pos <= 0 || pos >= len) return 0;
    /* Approximate: sin^2(π * pos / len) */
    uint32_t phase = (uint32_t)((int64_t)pos * PHASE_MAX / len);
    int32_t s = tex_sine(phase);
    return (s * s) >> 15; /* squared = Hann */
}

/* ── Spawn a new grain ───────────────────────────── */
static void spawn_grain(grain_t *g, float base_hz, int32_t character)
{
    /* Randomize frequency slightly */
    float hz = base_hz * (0.8f + (tex_rand() & 0x3FF) * 0.4f / 1024.0f);
    g->phase = tex_rand() << 16; /* random start phase */
    g->phase_inc = HZ_TO_INC(hz);
    g->amplitude = 8000 + (tex_rand() & 0x7FFF) / 4;
    g->window_len = 2000 + (tex_rand() & 0x3FFF); /* 2000-18383 samples */
    g->window_pos = 0;
    g->active = true;

    /* Character: more granular = shorter grains */
    if (character > 2048) {
        g->window_len = g->window_len * (4096 - character) / 2048;
        if (g->window_len < 200) g->window_len = 200;
    }
}

/* ── Trigger ─────────────────────────────────────── */
static void tex_trigger(voice_t *v, uint8_t voice_type,
                         uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    v->env_level = velocity * 256;
    v->env_decay = 4096 - params->decay;
    v->tick = 0;
    g_lfo_phase = 0;
    g_noise_state = 33333 + velocity;

    float base_hz = 60.0f + (params->tone * 400.0f / 4096.0f);

    /* Start all grains staggered */
    for (int i = 0; i < NUM_GRAINS; i++) {
        spawn_grain(&g_grains[i], base_hz, params->filter);
        /* Stagger start positions */
        g_grains[i].window_pos = -(i * 1000);
    }
}

/* ── Render ───────────────────────────────────────── */
static void tex_render(voice_t *v, audio_block_t *out)
{
    float base_hz = 60.0f + (v->params.tone * 400.0f / 4096.0f);
    int32_t density = v->params.noise; /* grain spawn rate */
    int32_t movement = v->params.param_b; /* LFO depth */
    int32_t character = v->params.filter;

    /* LFO for pitch modulation */
    uint32_t lfo_inc = HZ_TO_INC(0.1f + movement * 2.0f / 4096.0f);

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        int32_t sum = 0;

        /* LFO */
        g_lfo_phase += lfo_inc;
        int32_t lfo = tex_sine(g_lfo_phase); /* ±32767 */
        int32_t pitch_mod = (lfo * movement) >> 16;

        for (int g = 0; g < NUM_GRAINS; g++) {
            grain_t *gr = &g_grains[g];

            if (gr->window_pos < 0) {
                gr->window_pos++;
                continue;
            }

            if (!gr->active) {
                /* Respawn based on density */
                if ((tex_rand() & 0xFFF) < (density >> 1)) {
                    spawn_grain(gr, base_hz + pitch_mod, character);
                }
                continue;
            }

            /* Advance grain */
            gr->phase += gr->phase_inc + (uint32_t)(pitch_mod * 100);
            int32_t osc;

            if (character > 3000) {
                /* Noisy texture at high CHARACTER */
                osc = (int16_t)(tex_rand() - 16384);
            } else {
                osc = tex_sine(gr->phase);
            }

            /* Apply Hann window */
            int32_t win = hann_window(gr->window_pos, gr->window_len);
            int32_t grain_out = (osc * win) >> 15;
            grain_out = (grain_out * gr->amplitude) >> 15;

            sum += grain_out;

            gr->window_pos++;
            if (gr->window_pos >= gr->window_len) {
                gr->active = false;
            }
        }

        /* Scale down from grain sum */
        sum = sum / 3;

        /* Master envelope (very slow decay) */
        sum = (sum * v->env_level) >> 15;
        /* Decay only every 256 samples for ultra-slow */
        if ((v->tick & 0xFF) == 0) {
            v->env_level = (v->env_level * (4096 - (v->env_decay >> 6))) >> 12;
        }

        if (sum > 32767) sum = 32767;
        if (sum < -32767) sum = -32767;
        out->buf[i] = (sample_t)sum;

        v->tick++;
        if (v->env_level < 4) { v->active = false; break; }
    }
}

static void tex_init(void)
{
    memset(g_grains, 0, sizeof(g_grains));
    g_lfo_phase = 0;
    g_noise_state = 12345;
}

static const char* tex_param_name(uint8_t vt, uint8_t idx)
{
    static const char *names[] = {
        "PITCH", "SUSTAIN", "—", "DENSITY", "CHAR", "—", "SPREAD", "MOVEMENT"
    };
    return (idx < 8) ? names[idx] : "";
}

const engine_t engine_texture = {
    .name       = "TEXTURE",
    .id         = DX_ENGINE_TEXTURE,
    .num_types  = DX_TEX_NUM_TYPES,
    .init       = tex_init,
    .trigger    = tex_trigger,
    .render     = tex_render,
    .param_name = tex_param_name,
};
