/*
 * noise.c — Engine 3: NOISE synthesis
 * MPL-2.0
 *
 * Specialized metallic / noise percussion:
 * Hi-hat (closed/open), Ride, Crash, Noise Perc
 *
 * Uses: multi-square metallic source (808-style),
 * comb filter for resonance, bandpass for tone shaping.
 *
 * Params:
 *   tone    = bandpass center frequency
 *   decay   = envelope decay
 *   snap    = (unused)
 *   noise   = white noise vs metallic ratio
 *   filter  = bandpass Q / width
 *   drive   = comb filter feedback (metallic resonance)
 *   param_a = pitch (overall frequency shift)
 *   param_b = type select (white/pink/metallic/digital)
 */

#include "noise.h"

#define PHASE_MAX 0xFFFFFFFF
#define HZ_TO_INC(hz) ((uint32_t)((float)(hz) / DX_SAMPLE_RATE * PHASE_MAX))

/* ── LFSR noise ──────────────────────────────────── */
static inline int16_t noise_lfsr(int32_t *state)
{
    int32_t s = *state;
    int32_t bit = ((s >> 0) ^ (s >> 2) ^ (s >> 3) ^ (s >> 5)) & 1;
    s = (s >> 1) | (bit << 15);
    *state = s;
    return (int16_t)(s - 16384);
}

/* ── Metallic source: 6 square waves at inharmonic ratios ── */
static inline int32_t metallic_source(uint32_t phase)
{
    /* 808-style: ring mod of multiple square waves */
    static const uint32_t ratios[] = {
        1000, 1414, 1847, 2000, 3000, 4571
    };
    int32_t sum = 0;
    for (int r = 0; r < 6; r++) {
        uint32_t p = phase * ratios[r] / 1000;
        sum += (p > (PHASE_MAX / 2)) ? 4096 : -4096;
    }
    return sum; /* range: ±24576 */
}

/* ── Comb filter (metallic resonance) ────────────── */
#define COMB_MAX_DELAY 128
static int16_t comb_buf[COMB_MAX_DELAY];
static int comb_pos = 0;

static inline int32_t comb_filter(int32_t input, int32_t delay_samples,
                                   int32_t feedback)
{
    if (delay_samples < 1) delay_samples = 1;
    if (delay_samples >= COMB_MAX_DELAY) delay_samples = COMB_MAX_DELAY - 1;

    int read_pos = comb_pos - delay_samples;
    if (read_pos < 0) read_pos += COMB_MAX_DELAY;

    int32_t delayed = comb_buf[read_pos];
    int32_t out = input + (delayed * feedback >> 12);

    if (out > 32767) out = 32767;
    if (out < -32767) out = -32767;

    comb_buf[comb_pos] = (int16_t)out;
    comb_pos = (comb_pos + 1) % COMB_MAX_DELAY;

    return out;
}

/* ── Bandpass (SVF) ──────────────────────────────── */
static inline int32_t svf_bp(int32_t input, int32_t cutoff,
                              int32_t q, int32_t *state)
{
    int32_t f = cutoff >> 1;
    int32_t damp = 4096 - q;
    if (damp < 256) damp = 256;

    int32_t lp = state[0];
    int32_t bp = state[1];
    int32_t hp = input - lp - (bp * damp >> 12);
    bp += (f * hp) >> 12;
    lp += (f * bp) >> 12;
    state[0] = lp;
    state[1] = bp;
    return bp; /* bandpass output */
}

/* ── Trigger ─────────────────────────────────────── */
static void noise_trigger_fn(voice_t *v, uint8_t voice_type,
                              uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    v->env_level = velocity * 256;
    v->env_decay = 4096 - params->decay;
    v->tick = 0;
    v->noise_state = 54321 + velocity;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;

    /* Base frequency for metallic source */
    float base = 400.0f + (params->param_a * 600.0f / 4096.0f);
    v->phase = 0;
    v->phase_inc = HZ_TO_INC(base);

    /* Clear comb buffer */
    memset(comb_buf, 0, sizeof(comb_buf));
    comb_pos = 0;

    /* Set decay speed by voice type */
    switch (voice_type) {
        case DX_NOISE_HIHAT_C:
            v->pitch_decay = 4096 - (v->env_decay >> 1); /* fast */
            break;
        case DX_NOISE_HIHAT_O:
            v->pitch_decay = 4096 - (v->env_decay >> 4); /* medium */
            break;
        case DX_NOISE_RIDE:
            v->pitch_decay = 4096 - (v->env_decay >> 5); /* slow */
            break;
        case DX_NOISE_CRASH:
            v->pitch_decay = 4096 - (v->env_decay >> 6); /* very slow */
            break;
        default:
            v->pitch_decay = 4096 - (v->env_decay >> 2);
            break;
    }
}

/* ── Render ───────────────────────────────────────── */
static void noise_render_fn(voice_t *v, audio_block_t *out)
{
    int32_t metal_mix = 4096 - v->params.noise; /* metallic vs noise */
    int32_t comb_fb = v->params.drive;
    int32_t comb_delay = 4 + (4096 - v->params.param_a) * 60 / 4096;
    int32_t bp_cutoff = v->params.tone + 1500;
    int32_t bp_q = v->params.filter;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Metallic source */
        v->phase += v->phase_inc;
        int32_t metal = metallic_source(v->phase);
        metal = metal >> 2; /* scale down */

        /* White noise */
        int32_t noise = noise_lfsr(&v->noise_state) << 1;

        /* Mix metallic + noise */
        int32_t mix = (metal * metal_mix + noise * v->params.noise) >> 12;

        /* Comb filter for metallic ring */
        if (comb_fb > 100) {
            mix = comb_filter(mix, comb_delay, comb_fb);
        }

        /* Bandpass filter for tone shaping */
        mix = svf_bp(mix, bp_cutoff, bp_q, v->filter_state);

        /* Amplitude envelope */
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * v->pitch_decay) >> 12;

        if (mix > 32767) mix = 32767;
        if (mix < -32767) mix = -32767;
        out->buf[i] = (sample_t)mix;

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

static void noise_init_fn(void) { }

static const char* noise_param_name_fn(uint8_t vt, uint8_t idx)
{
    static const char *names[] = {
        "TONE", "DECAY", "—", "NOISE", "WIDTH", "METAL", "PITCH", "TYPE"
    };
    return (idx < 8) ? names[idx] : "";
}

const engine_t engine_noise = {
    .name       = "NOISE",
    .id         = DX_ENGINE_NOISE,
    .num_types  = DX_NOISE_NUM_TYPES,
    .init       = noise_init_fn,
    .trigger    = noise_trigger_fn,
    .render     = noise_render_fn,
    .param_name = noise_param_name_fn,
};
