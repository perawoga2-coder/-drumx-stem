/*
 * analog.c — Engine 1: ANALOG drum synthesis
 * MPL-2.0
 *
 * Synthesizes classic analog drum sounds (808/909 style):
 * Kick, Snare, Clap, Closed HiHat, Open HiHat,
 * Tom (Low/Mid/Hi), Rimshot
 *
 * Written fresh — no GPL code copied.
 * Inspired by studying how 808/909 circuits work
 * (pitch envelope + noise + filter + VCA).
 */

#include "analog.h"
#include <stdlib.h>

/* ── Constants ───────────────────────────────────── */
#define PHASE_MAX       0xFFFFFFFF
#define PI2_SHIFT       32          /* 2^32 = full cycle */

/* Convert Hz to phase increment at 44100 Hz sample rate */
#define HZ_TO_INC(hz)  ((uint32_t)((float)(hz) / DX_SAMPLE_RATE * PHASE_MAX))

/* ── LFSR noise generator (16-bit) ───────────────── */
static inline int16_t lfsr_next(int32_t *state)
{
    /* Galois LFSR, taps at 16,14,13,11 */
    int32_t s = *state;
    int16_t bit = ((s >> 0) ^ (s >> 2) ^ (s >> 3) ^ (s >> 5)) & 1;
    s = (s >> 1) | (bit << 15);
    *state = s;
    return (int16_t)(s - 16384); /* center around 0 */
}

/* ── Sine approximation (phase → sample) ─────────── */
static inline sample_t fast_sine(uint32_t phase)
{
    /*
     * Parabolic sine approximation, good enough for drums.
     * Input: 0..0xFFFFFFFF = 0..2π
     * Output: -32767..32767
     */
    int32_t x = (int32_t)(phase >> 1);  /* 0..0x7FFFFFFF */
    /* Scale to -1..1 range in Q15 */
    int32_t s = (x >> 16) - 16384;
    /* Parabola: 4*x*(1-|x|) */
    int32_t abs_s = s < 0 ? -s : s;
    int32_t y = (4 * s * (16384 - abs_s)) >> 14;
    /* Second pass for better accuracy */
    int32_t abs_y = y < 0 ? -y : y;
    y = y + ((y * (16384 - abs_y) * 3) >> 15 >> 3);
    /* Clamp */
    if (y > 32767) y = 32767;
    if (y < -32767) y = -32767;
    return (sample_t)y;
}

/* ── Soft clip (tanh approximation) ──────────────── */
static inline sample_t soft_clip(int32_t x, param_t drive)
{
    if (drive == 0) {
        return (sample_t)(x > 32767 ? 32767 : (x < -32767 ? -32767 : x));
    }
    /* drive: 0-4095, scale input */
    int32_t gained = (x * (4096 + drive * 4)) >> 12;
    /* Cubic soft clip: 1.5x - 0.5x^3 */
    if (gained > 32767) gained = 32767;
    if (gained < -32767) gained = -32767;
    int32_t x_norm = gained; /* already in range */
    int32_t x3 = (x_norm * x_norm >> 15) * x_norm >> 15;
    int32_t out = (3 * x_norm - x3) >> 1;
    if (out > 32767) out = 32767;
    if (out < -32767) out = -32767;
    return (sample_t)out;
}

/* ── SVF filter (State Variable Filter) ──────────── */
static inline sample_t svf_lp(sample_t input, int32_t cutoff,
                                int32_t reso, int32_t *state)
{
    /* cutoff: 0-4095 → frequency coefficient */
    int32_t f = cutoff >> 1;    /* 0-2047 */
    int32_t q = 4096 - reso;   /* damping */
    if (q < 512) q = 512;

    int32_t lp = state[0];
    int32_t bp = state[1];

    int32_t hp = input - lp - (bp * q >> 12);
    bp += (f * hp) >> 12;
    lp += (f * bp) >> 12;

    state[0] = lp;
    state[1] = bp;

    return (sample_t)(lp > 32767 ? 32767 : (lp < -32767 ? -32767 : lp));
}

/* ══════════════════════════════════════════════════ */
/*                   KICK DRUM                       */
/* ══════════════════════════════════════════════════ */
static void kick_trigger(voice_t *v)
{
    /* Pitch envelope: start high, sweep down */
    uint32_t tone = v->params.tone;         /* 0-4095 */
    float base_hz = 40.0f + (tone * 60.0f / 4096.0f);  /* 40-100 Hz */
    float start_hz = base_hz * 8.0f;        /* pitch sweep starts 8x higher */

    v->phase = 0;
    v->phase_inc = HZ_TO_INC(start_hz);
    v->env_level = (v->velocity * 256);     /* velocity → amplitude */
    v->env_decay = 4096 - v->params.decay;  /* higher decay = slower */
    v->pitch_env = HZ_TO_INC(start_hz) - HZ_TO_INC(base_hz);
    v->pitch_decay = 4096 - (v->params.snap >> 1); /* snap controls pitch env speed */

    /* Click transient */
    v->tick = 0;
}

static void kick_render(voice_t *v, audio_block_t *out)
{
    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Pitch envelope decay */
        v->pitch_env = (v->pitch_env * v->pitch_decay) >> 12;
        uint32_t current_inc = v->phase_inc - (uint32_t)v->pitch_env;

        /* Oscillator */
        v->phase += current_inc;
        int32_t osc = fast_sine(v->phase);

        /* Click transient (first ~2ms) */
        int32_t click = 0;
        if (v->tick < 88) { /* ~2ms at 44100 */
            click = (int32_t)(v->params.snap) * (88 - v->tick) / 88;
            click = (click * lfsr_next(&v->noise_state)) >> 12;
        }

        /* Mix osc + click */
        int32_t mix = osc + click;

        /* Amplitude envelope (exponential decay) */
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> 3))) >> 12;

        /* Drive */
        out->buf[i] = soft_clip(mix, v->params.drive);

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*                   SNARE DRUM                      */
/* ══════════════════════════════════════════════════ */
static void snare_trigger(voice_t *v)
{
    float tone_hz = 150.0f + (v->params.tone * 100.0f / 4096.0f); /* 150-250 Hz */
    v->phase = 0;
    v->phase_inc = HZ_TO_INC(tone_hz);
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->pitch_env = HZ_TO_INC(tone_hz * 2.0f);
    v->pitch_decay = 3800;
    v->noise_state = 12345 + v->tick;
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;
}

static void snare_render(voice_t *v, audio_block_t *out)
{
    int32_t noise_mix = v->params.noise; /* 0-4095: noise vs tone ratio */

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Pitch envelope */
        v->pitch_env = (v->pitch_env * v->pitch_decay) >> 12;
        v->phase += v->phase_inc + (uint32_t)v->pitch_env;

        /* Tone (sine body) */
        int32_t tone = fast_sine(v->phase);

        /* Noise (filtered) */
        int32_t noise = lfsr_next(&v->noise_state) << 1;
        noise = svf_lp(noise, v->params.filter, 1024, v->filter_state);

        /* Mix tone + noise based on NOISE param */
        int32_t mix = (tone * (4096 - noise_mix) + noise * noise_mix) >> 12;

        /* Snap transient */
        if (v->tick < 44) {
            int32_t snap = (v->params.snap * (44 - v->tick)) / 44;
            mix += snap * 4;
        }

        /* Amplitude envelope */
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> 2))) >> 12;

        out->buf[i] = soft_clip(mix, v->params.drive);

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*                   CLAP                            */
/* ══════════════════════════════════════════════════ */
static void clap_trigger(voice_t *v)
{
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->noise_state = 54321;
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;
}

static void clap_render(voice_t *v, audio_block_t *out)
{
    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Noise burst */
        int32_t noise = lfsr_next(&v->noise_state) << 1;

        /* Clap = 3 staggered bursts (~1-3ms apart) */
        int32_t env = 0;
        uint32_t t = v->tick;
        /* Burst 1: 0-30 samples */
        if (t < 30) env = 32767;
        /* Gap: 30-50 */
        else if (t < 50) env = 0;
        /* Burst 2: 50-80 */
        else if (t < 80) env = 28000;
        /* Gap: 80-100 */
        else if (t < 100) env = 0;
        /* Burst 3: 100-130 (into decay tail) */
        else if (t < 130) env = 24000;
        /* Decay tail */
        else env = v->env_level;

        int32_t mix = (noise * env) >> 15;

        /* Bandpass filter for body */
        mix = svf_lp(mix, v->params.filter + 2048, 2048, v->filter_state);

        /* Amplitude decay (for tail after burst 3) */
        if (t >= 130) {
            v->env_level = (v->env_level * (4096 - (v->env_decay >> 2))) >> 12;
        }

        out->buf[i] = soft_clip(mix, v->params.drive);

        v->tick++;
        if (t > 130 && v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*                 HI-HAT (closed / open)            */
/* ══════════════════════════════════════════════════ */
static void hihat_trigger(voice_t *v)
{
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->noise_state = 98765;
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;

    /* 808-style metallic: square waves at inharmonic ratios */
    float base = 400.0f + (v->params.tone * 300.0f / 4096.0f);
    v->phase_inc = HZ_TO_INC(base);
    v->phase = 0;
}

static void hihat_render(voice_t *v, audio_block_t *out)
{
    bool is_open = (v->voice_type == DX_ANALOG_HIHAT_O);
    int32_t decay_rate = is_open ?
        (4096 - (v->env_decay >> 4)) :  /* open: slow decay */
        (4096 - (v->env_decay >> 1));    /* closed: fast decay */

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Metallic tone: mix of square waves at inharmonic ratios */
        v->phase += v->phase_inc;
        int32_t sq1 = (v->phase > (PHASE_MAX / 2)) ? 16384 : -16384;

        uint32_t phase2 = v->phase * 1414 / 1000; /* ratio 1.414 */
        int32_t sq2 = (phase2 > (PHASE_MAX / 2)) ? 16384 : -16384;

        uint32_t phase3 = v->phase * 1847 / 1000; /* ratio 1.847 */
        int32_t sq3 = (phase3 > (PHASE_MAX / 2)) ? 16384 : -16384;

        /* Mix metallic + white noise */
        int32_t metallic = (sq1 + sq2 + sq3) / 3;
        int32_t noise = lfsr_next(&v->noise_state);
        int32_t mix = (metallic * (4096 - v->params.noise)
                     + noise * v->params.noise) >> 12;

        /* Highpass filter (using SVF bandpass with high cutoff) */
        mix = svf_lp(mix, v->params.filter + 3000, 512, v->filter_state);

        /* Amplitude envelope */
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * decay_rate) >> 12;

        out->buf[i] = soft_clip(mix, v->params.drive);

        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*                   TOM                             */
/* ══════════════════════════════════════════════════ */
static void tom_trigger(voice_t *v)
{
    /* Low=80Hz, Mid=120Hz, Hi=180Hz based on voice_type */
    float hz_table[] = { 80.0f, 120.0f, 180.0f };
    int idx = v->voice_type - DX_ANALOG_TOM_L;
    if (idx < 0 || idx > 2) idx = 0;

    float base_hz = hz_table[idx] + (v->params.tone * 40.0f / 4096.0f);
    v->phase = 0;
    v->phase_inc = HZ_TO_INC(base_hz);
    v->env_level = v->velocity * 256;
    v->env_decay = 4096 - v->params.decay;
    v->pitch_env = HZ_TO_INC(base_hz * 3.0f);
    v->pitch_decay = 3600;
    v->tick = 0;
}

static void tom_render(voice_t *v, audio_block_t *out)
{
    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        v->pitch_env = (v->pitch_env * v->pitch_decay) >> 12;
        v->phase += v->phase_inc + (uint32_t)v->pitch_env;
        int32_t osc = fast_sine(v->phase);

        /* Light noise layer */
        int32_t noise = (lfsr_next(&v->noise_state) * v->params.noise) >> 14;
        int32_t mix = osc + noise;

        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * (4096 - (v->env_decay >> 2))) >> 12;

        out->buf[i] = soft_clip(mix, v->params.drive);
        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*                 RIMSHOT                           */
/* ══════════════════════════════════════════════════ */
static void rim_trigger(voice_t *v)
{
    float hz = 500.0f + (v->params.tone * 400.0f / 4096.0f);
    v->phase = 0;
    v->phase_inc = HZ_TO_INC(hz);
    v->env_level = v->velocity * 256;
    v->env_decay = 3900; /* short fixed decay */
    v->tick = 0;
    v->filter_state[0] = 0;
    v->filter_state[1] = 0;
}

static void rim_render(voice_t *v, audio_block_t *out)
{
    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        v->phase += v->phase_inc;
        int32_t osc = fast_sine(v->phase);

        /* Sharp bandpass for metallic ring */
        osc = svf_lp(osc, v->params.filter + 2500, 3200, v->filter_state);

        /* Very short click + ring */
        int32_t click = 0;
        if (v->tick < 20) {
            click = 32767 * (20 - v->tick) / 20;
        }

        int32_t mix = osc + click;
        mix = (mix * v->env_level) >> 15;
        v->env_level = (v->env_level * v->env_decay) >> 12;

        out->buf[i] = soft_clip(mix, v->params.drive);
        v->tick++;
        if (v->env_level < 8) { v->active = false; break; }
    }
}

/* ══════════════════════════════════════════════════ */
/*           ANALOG ENGINE DISPATCH                  */
/* ══════════════════════════════════════════════════ */

void analog_init(void)
{
    /* Nothing to init for analog engine */
}

void analog_trigger(voice_t *v, uint8_t voice_type,
                    uint8_t velocity, const engine_params_t *params)
{
    v->params = *params;
    v->noise_state = 12345 + velocity;

    switch (voice_type) {
        case DX_ANALOG_KICK:    kick_trigger(v);   break;
        case DX_ANALOG_SNARE:   snare_trigger(v);  break;
        case DX_ANALOG_CLAP:    clap_trigger(v);   break;
        case DX_ANALOG_HIHAT_C:
        case DX_ANALOG_HIHAT_O: hihat_trigger(v);  break;
        case DX_ANALOG_TOM_L:
        case DX_ANALOG_TOM_M:
        case DX_ANALOG_TOM_H:   tom_trigger(v);   break;
        case DX_ANALOG_RIM:     rim_trigger(v);    break;
        default: v->active = false; break;
    }
}

void analog_render(voice_t *v, audio_block_t *out)
{
    switch (v->voice_type) {
        case DX_ANALOG_KICK:    kick_render(v, out);   break;
        case DX_ANALOG_SNARE:   snare_render(v, out);  break;
        case DX_ANALOG_CLAP:    clap_render(v, out);   break;
        case DX_ANALOG_HIHAT_C:
        case DX_ANALOG_HIHAT_O: hihat_render(v, out);  break;
        case DX_ANALOG_TOM_L:
        case DX_ANALOG_TOM_M:
        case DX_ANALOG_TOM_H:   tom_render(v, out);   break;
        case DX_ANALOG_RIM:     rim_render(v, out);    break;
        default: v->active = false; break;
    }
}

const char* analog_param_name(uint8_t voice_type, uint8_t param_idx)
{
    static const char *names[] = {
        "TONE", "DECAY", "SNAP", "NOISE", "FILTER", "DRIVE", "", ""
    };
    if (param_idx < 6) return names[param_idx];
    return "";
}

/* ── Engine descriptor ───────────────────────────── */
const engine_t engine_analog = {
    .name       = "ANALOG",
    .id         = DX_ENGINE_ANALOG,
    .num_types  = DX_ANALOG_NUM_TYPES,
    .init       = analog_init,
    .trigger    = analog_trigger,
    .render     = analog_render,
    .param_name = analog_param_name,
};
