/*
 * engine.h — Common drum engine interface
 * MPL-2.0
 *
 * Every drum engine implements this interface.
 * The sequencer triggers voices through engine_trigger(),
 * and the mixer calls engine_render() each audio block.
 */

#ifndef ENGINE_H
#define ENGINE_H

#include "../drumx.h"

/* ── Engine parameter (per voice) ────────────────── */
typedef struct {
    param_t  tone;          /* pitch / frequency */
    param_t  decay;         /* amplitude envelope decay */
    param_t  snap;          /* transient / click */
    param_t  noise;         /* noise amount */
    param_t  filter;        /* filter cutoff */
    param_t  drive;         /* distortion amount */
    param_t  param_a;       /* engine-specific A */
    param_t  param_b;       /* engine-specific B */
} engine_params_t;

/* ── Voice state (one active sound) ──────────────── */
typedef struct {
    bool     active;        /* currently sounding */
    uint8_t  engine_id;     /* which engine */
    uint8_t  voice_type;    /* sub-type within engine (kick/snare/etc) */
    uint8_t  velocity;      /* trigger velocity 0-127 */

    /* internal state — engine uses these freely */
    uint32_t phase;         /* oscillator phase accumulator */
    uint32_t phase_inc;     /* phase increment (frequency) */
    int32_t  env_level;     /* envelope current level */
    int32_t  env_decay;     /* envelope decay rate */
    int32_t  pitch_env;     /* pitch envelope level */
    int32_t  pitch_decay;   /* pitch envelope decay rate */
    int32_t  noise_state;   /* LFSR state for noise */
    int32_t  filter_state[2]; /* filter memory */
    uint32_t sample_pos;    /* sample playback position */
    uint32_t tick;          /* sample counter since trigger */

    engine_params_t params; /* current parameters */
} voice_t;

/* ── Engine vtable (each engine implements these) ── */
typedef struct {
    const char *name;       /* e.g. "ANALOG", "FM", "NOISE" */
    uint8_t    id;          /* DX_ENGINE_xxx */
    uint8_t    num_types;   /* how many voice types (kick/snare/etc) */

    /* Initialize engine (called once at boot) */
    void (*init)(void);

    /* Trigger a new note */
    void (*trigger)(voice_t *v, uint8_t voice_type,
                    uint8_t velocity, const engine_params_t *params);

    /* Render one block of audio */
    void (*render)(voice_t *v, audio_block_t *out);

    /* Get parameter name for UI */
    const char* (*param_name)(uint8_t voice_type, uint8_t param_idx);

} engine_t;

/* ── Engine registry ─────────────────────────────── */
extern const engine_t *dx_engines[DX_NUM_ENGINES];

void engines_init(void);

/* ── Voice pool ──────────────────────────────────── */
extern voice_t dx_voices[DX_NUM_TRACKS];

void voice_trigger(uint8_t track, uint8_t engine_id,
                   uint8_t voice_type, uint8_t velocity,
                   const engine_params_t *params);

void voice_render_all(stereo_block_t *out);

/* ── Voice type names per engine ─────────────────── */

/* ANALOG engine voice types */
#define DX_ANALOG_KICK      0
#define DX_ANALOG_SNARE     1
#define DX_ANALOG_CLAP      2
#define DX_ANALOG_HIHAT_C   3  /* closed */
#define DX_ANALOG_HIHAT_O   4  /* open */
#define DX_ANALOG_TOM_L     5
#define DX_ANALOG_TOM_M     6
#define DX_ANALOG_TOM_H     7
#define DX_ANALOG_RIM       8
#define DX_ANALOG_NUM_TYPES 9

/* FM engine voice types */
#define DX_FM_KICK          0
#define DX_FM_SNARE         1
#define DX_FM_TOM           2
#define DX_FM_CYMBAL        3
#define DX_FM_PERC          4
#define DX_FM_BELL          5
#define DX_FM_NUM_TYPES     6

/* NOISE engine voice types */
#define DX_NOISE_HIHAT_C    0
#define DX_NOISE_HIHAT_O    1
#define DX_NOISE_RIDE       2
#define DX_NOISE_CRASH      3
#define DX_NOISE_PERC       4
#define DX_NOISE_NUM_TYPES  5

#endif /* ENGINE_H */
