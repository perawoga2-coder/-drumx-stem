/*
 * sample.c — Engine 5: SAMPLE player
 * MPL-2.0
 *
 * Plays back WAV samples from flash bank (16 slots).
 * Samples are loaded via web editor (Chrome/Edge USB).
 *
 * Params:
 *   tone    = PITCH (semitone shift, 2048 = unity)
 *   decay   = envelope override (shorter than sample)
 *   snap    = START point (0-4095 maps to sample range)
 *   noise   = (unused)
 *   filter  = LP filter cutoff
 *   drive   = BIT CRUSH (0=24bit, 4095=8bit)
 *   param_a = LENGTH (playback length)
 *   param_b = (unused)
 */

#include "sample.h"

sample_slot_t dx_sample_bank[DX_SAMPLE_SLOTS];

/* ── SVF lowpass ─────────────────────────────────── */
static inline int32_t smp_filter(int32_t input, int32_t cutoff, int32_t *state)
{
    int32_t f = cutoff >> 1;
    int32_t lp = state[0];
    int32_t bp = state[1];
    int32_t hp = input - lp - (bp * 2048 >> 12);
    bp += (f * hp) >> 12;
    lp += (f * bp) >> 12;
    state[0] = lp;
    state[1] = bp;
    return lp;
}

static void sample_init(void)
{
    memset(dx_sample_bank, 0, sizeof(dx_sample_bank));
}

static void sample_trigger(voice_t *v, uint8_t voice_type,
                            uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    v->env_level = velocity * 256;
    v->env_decay = 4096 - params->decay;
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;

    /* voice_type selects sample slot (0-15) */
    uint8_t slot = voice_type;
    if (slot >= DX_SAMPLE_SLOTS) slot = 0;

    if (!dx_sample_bank[slot].loaded) {
        v->active = false;
        return;
    }

    /* Start point */
    uint32_t start = (params->snap * dx_sample_bank[slot].length) >> 12;
    v->sample_pos = start << 16; /* fixed-point 16.16 */

    /* Pitch: 2048 = unity, calculate playback rate */
    /* semitone shift: each 341 units = 1 semitone (4096/12) */
    int32_t pitch_offset = (int32_t)params->tone - 2048;
    float rate = 1.0f;
    if (pitch_offset != 0) {
        /* Approximate: 2^(offset/4096) */
        rate = 1.0f + (pitch_offset * 0.000585f); /* rough linear approx */
    }
    v->phase_inc = (uint32_t)(rate * 65536.0f); /* 16.16 fixed point */

    /* Store slot index */
    v->phase = slot;

    /* Playback length */
    uint32_t max_len = dx_sample_bank[slot].length - start;
    if (params->param_a < 4095) {
        uint32_t len = (params->param_a * max_len) >> 12;
        if (len < 4) len = 4;
        v->pitch_decay = len; /* reuse as max length */
    } else {
        v->pitch_decay = max_len;
    }
}

static void sample_render(voice_t *v, audio_block_t *out)
{
    uint8_t slot = (uint8_t)v->phase;
    if (slot >= DX_SAMPLE_SLOTS || !dx_sample_bank[slot].loaded) {
        v->active = false;
        return;
    }

    sample_slot_t *smp = &dx_sample_bank[slot];
    int32_t bit_crush = v->params.drive >> 9; /* 0-7 bit reduction */
    int32_t filter_cutoff = v->params.filter;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Get sample position (integer part of 16.16) */
        uint32_t pos = v->sample_pos >> 16;

        /* Check bounds */
        if (pos >= smp->length || (pos - (v->params.snap * smp->length >> 12)) >= (uint32_t)v->pitch_decay) {
            v->active = false;
            break;
        }

        /* Linear interpolation */
        int32_t s0 = smp->data[pos];
        int32_t s1 = (pos + 1 < smp->length) ? smp->data[pos + 1] : s0;
        int32_t frac = (v->sample_pos >> 8) & 0xFF;
        int32_t sample = s0 + ((s1 - s0) * frac >> 8);

        /* Bit crush */
        if (bit_crush > 0) {
            sample = (sample >> bit_crush) << bit_crush;
        }

        /* Filter */
        if (filter_cutoff < 4000) {
            sample = smp_filter(sample, filter_cutoff, v->filter_state);
        }

        /* Amplitude envelope */
        sample = (sample * v->env_level) >> 15;
        if (v->params.decay < 4000) {
            v->env_level = (v->env_level * (4096 - (v->env_decay >> 3))) >> 12;
        }

        if (sample > 32767) sample = 32767;
        if (sample < -32767) sample = -32767;
        out->buf[i] = (sample_t)sample;

        /* Advance position */
        v->sample_pos += v->phase_inc;
        v->tick++;
    }
}

static const char* sample_param_name(uint8_t vt, uint8_t idx)
{
    static const char *names[] = {
        "PITCH", "DECAY", "START", "—", "FILTER", "CRUSH", "LENGTH", "—"
    };
    return (idx < 8) ? names[idx] : "";
}

const engine_t engine_sample = {
    .name       = "SAMPLE",
    .id         = DX_ENGINE_SAMPLE,
    .num_types  = DX_SAMPLE_SLOTS,
    .init       = sample_init,
    .trigger    = sample_trigger,
    .render     = sample_render,
    .param_name = sample_param_name,
};
