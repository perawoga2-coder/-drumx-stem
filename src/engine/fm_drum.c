/*
 * fm_drum.c — Engine 2: FM drum synthesis (DX / Machinedrum EFM style)
 * MPL-2.0
 *
 * 2-operator FM: carrier + modulator.
 * Params map to:
 *   tone    = carrier frequency
 *   decay   = amplitude envelope
 *   snap    = pitch envelope depth (SWEEP)
 *   noise   = noise mix
 *   filter  = FM depth (modulation index)
 *   drive   = feedback (self-modulation)
 *   param_a = ratio (carrier:modulator)
 *   param_b = color (harmonics)
 */

#include "fm_drum.h"
#include <stdlib.h>

#define PHASE_MAX 0xFFFFFFFF
#define HZ_TO_INC(hz) ((uint32_t)((float)(hz) / DX_SAMPLE_RATE * PHASE_MAX))

/* ── Sine lookup (same as analog) ────────────────── */
static inline sample_t fm_sine(uint32_t phase)
{
    int32_t x = (int32_t)(phase >> 1);
    int32_t s = (x >> 16) - 16384;
    int32_t abs_s = s < 0 ? -s : s;
    int32_t y = (4 * s * (16384 - abs_s)) >> 14;
    int32_t abs_y = y < 0 ? -y : y;
    y = y + ((y * (16384 - abs_y) * 3) >> 15 >> 3);
    if (y > 32767) y = 32767;
    if (y < -32767) y = -32767;
    return (sample_t)y;
}

/* ── Voice state extensions (packed into voice_t fields) ── */
/* phase     = carrier phase */
/* phase_inc = carrier freq */
/* pitch_env = mod phase */
/* noise_state reused for mod_inc */
/* sample_pos  reused for feedback memory */

/* ── FM Kick ─────────────────────────────────────── */
static void fm_kick_trigger(voice_t *v)
{
    float fc = 50.0f + (v->params.tone * 50.0f / 4096.0f);
    float ratio = 1.0f + (v->params.param_a * 3.0f / 4096.0f);

    v->phase = 0;
    v->phase_inc = HZ_TO_INC(fc);
    v->pitch_env = 0;  /* mod phase */
    v->noise_state = (int32_t)HZ_TO_INC(fc * ratio); /* mod inc */
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->pitch_decay = HZ_TO_INC(fc * 6.0f); /* pitch sweep */
    v->sample_pos = 0; /* feedback memory */
    v->tick = 0;
}

static void fm_kick_render(voice_t *v, audio_block_t *out)
{
    int32_t fm_depth = v->params.filter * 8;  /* mod index */
    int32_t feedback = v->params.drive;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Pitch sweep (exponential decay) */
        v->pitch_decay = (v->pitch_decay * 3900) >> 12;

        /* Modulator with feedback */
        uint32_t mod_phase = (uint32_t)v->pitch_env;
        int32_t fb = (int32_t)v->sample_pos * feedback >> 12;
        int32_t mod_out = fm_sine(mod_phase + (uint32_t)fb);
        v->pitch_env += (uint32_t)v->noise_state;

        /* Carrier with FM */
        int32_t fm_mod = (mod_out * fm_depth) >> 15;
        v->phase += v->phase_inc + (uint32_t)v->pitch_decay;
        int32_t carrier = fm_sine(v->phase + (uint32_t)fm_mod);

        v->sample_pos = (uint32_t)mod_out; /* store for feedback */

        /* Envelope */
        int32_t mix = (carrier * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> 3))) >> 12;

        if (mix > 32767) mix = 32767;
        if (mix < -32767) mix = -32767;
        out->buf[i] = (sample_t)mix;

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ── FM Snare ────────────────────────────────────── */
static void fm_snare_trigger(voice_t *v)
{
    float fc = 180.0f + (v->params.tone * 100.0f / 4096.0f);
    float ratio = 1.47f + (v->params.param_a * 2.0f / 4096.0f);

    v->phase = 0;
    v->phase_inc = HZ_TO_INC(fc);
    v->pitch_env = 0;
    v->noise_state = (int32_t)HZ_TO_INC(fc * ratio);
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->pitch_decay = HZ_TO_INC(fc * 2.0f);
    v->sample_pos = 0;
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;
}

static void fm_snare_render(voice_t *v, audio_block_t *out)
{
    int32_t fm_depth = v->params.filter * 6;
    int32_t noise_mix = v->params.noise;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        v->pitch_decay = (v->pitch_decay * 3800) >> 12;

        uint32_t mod_phase = (uint32_t)v->pitch_env;
        int32_t mod_out = fm_sine(mod_phase);
        v->pitch_env += (uint32_t)v->noise_state;

        int32_t fm_mod = (mod_out * fm_depth) >> 15;
        v->phase += v->phase_inc + (uint32_t)v->pitch_decay;
        int32_t carrier = fm_sine(v->phase + (uint32_t)fm_mod);

        /* Noise layer */
        int32_t s = v->filter_state[0];
        int32_t bit = ((s >> 0) ^ (s >> 2) ^ (s >> 3) ^ (s >> 5)) & 1;
        s = (s >> 1) | (bit << 15);
        v->filter_state[0] = s;
        int32_t noise = (int16_t)(s - 16384) << 1;

        int32_t mix = (carrier * (4096 - noise_mix) + noise * noise_mix) >> 12;
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> 2))) >> 12;

        if (mix > 32767) mix = 32767;
        if (mix < -32767) mix = -32767;
        out->buf[i] = (sample_t)mix;

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ── FM Cymbal / Bell / Tom / Perc (shared render) ── */
static void fm_generic_trigger(voice_t *v)
{
    float fc;
    float ratio;

    switch (v->voice_type) {
        case DX_FM_TOM:
            fc = 100.0f + (v->params.tone * 80.0f / 4096.0f);
            ratio = 1.0f + (v->params.param_a * 2.0f / 4096.0f);
            break;
        case DX_FM_CYMBAL:
            fc = 300.0f + (v->params.tone * 400.0f / 4096.0f);
            ratio = 1.414f + (v->params.param_a * 3.0f / 4096.0f);
            break;
        case DX_FM_BELL:
            fc = 400.0f + (v->params.tone * 600.0f / 4096.0f);
            ratio = 2.0f + (v->params.param_a * 1.0f / 4096.0f);
            break;
        default: /* PERC */
            fc = 200.0f + (v->params.tone * 300.0f / 4096.0f);
            ratio = 1.84f + (v->params.param_a * 2.5f / 4096.0f);
            break;
    }

    v->phase = 0;
    v->phase_inc = HZ_TO_INC(fc);
    v->pitch_env = 0;
    v->noise_state = (int32_t)HZ_TO_INC(fc * ratio);
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->pitch_decay = 0;
    v->sample_pos = 0;
    v->tick = 0;
}

static void fm_generic_render(voice_t *v, audio_block_t *out)
{
    int32_t fm_depth = v->params.filter * 8;
    int32_t feedback = v->params.drive;
    int32_t decay_speed = (v->voice_type == DX_FM_BELL) ? 5 : 3;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        uint32_t mod_phase = (uint32_t)v->pitch_env;
        int32_t fb = (int32_t)v->sample_pos * feedback >> 12;
        int32_t mod_out = fm_sine(mod_phase + (uint32_t)fb);
        v->pitch_env += (uint32_t)v->noise_state;

        int32_t fm_mod = (mod_out * fm_depth) >> 15;
        v->phase += v->phase_inc;
        int32_t carrier = fm_sine(v->phase + (uint32_t)fm_mod);

        /* Second modulator for cymbal (inharmonic metallic) */
        if (v->voice_type == DX_FM_CYMBAL) {
            uint32_t mod2_phase = (uint32_t)v->pitch_env * 1847 / 1000;
            int32_t mod2 = fm_sine(mod2_phase);
            carrier = (carrier + mod2) >> 1;
        }

        v->sample_pos = (uint32_t)mod_out;

        int32_t mix = (carrier * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> decay_speed))) >> 12;

        if (mix > 32767) mix = 32767;
        if (mix < -32767) mix = -32767;
        out->buf[i] = (sample_t)mix;

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ── FM Engine dispatch ──────────────────────────── */
static void fm_init(void) { }

static void fm_trigger(voice_t *v, uint8_t voice_type,
                       uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    switch (voice_type) {
        case DX_FM_KICK:  fm_kick_trigger(v);  break;
        case DX_FM_SNARE: fm_snare_trigger(v); break;
        default:          fm_generic_trigger(v); break;
    }
}

static void fm_render(voice_t *v, audio_block_t *out)
{
    switch (v->voice_type) {
        case DX_FM_KICK:  fm_kick_render(v, out);  break;
        case DX_FM_SNARE: fm_snare_render(v, out); break;
        default:          fm_generic_render(v, out); break;
    }
}

static const char* fm_param_name(uint8_t vt, uint8_t idx)
{
    static const char *names[] = {
        "TONE", "DECAY", "SWEEP", "NOISE", "FM DEPTH", "FEEDBACK", "RATIO", "COLOR"
    };
    return (idx < 8) ? names[idx] : "";
}

const engine_t engine_fm_drum = {
    .name       = "FM",
    .id         = DX_ENGINE_FM,
    .num_types  = DX_FM_NUM_TYPES,
    .init       = fm_init,
    .trigger    = fm_trigger,
    .render     = fm_render,
    .param_name = fm_param_name,
};
