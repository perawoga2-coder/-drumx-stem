/*
 * sequencer.h — 64-step drum sequencer
 * MPL-2.0
 */

#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "../drumx.h"
#include "../engine/engine.h"
#include "clock.h"

/* ── Step conditions ─────────────────────────────── */
#define DX_COND_ALWAYS      0
#define DX_COND_FILL        1   /* play only during fill */
#define DX_COND_NOT_FILL    2   /* skip during fill */
#define DX_COND_1_OF_2      3   /* play every other bar */
#define DX_COND_1_OF_3      4
#define DX_COND_1_OF_4      5

/* ── Step data ───────────────────────────────────── */
typedef struct {
    uint8_t  note;              /* drum note (voice type) */
    uint8_t  velocity;          /* 0 = off, 1-127 = on */
    uint8_t  probability;       /* 0-100 (100 = always) */
    uint8_t  condition;         /* DX_COND_xxx */
    int8_t   micro_timing;      /* -23..+23 ticks offset */
    uint8_t  ratchet;           /* 0=off, 1-4 retrigs */
    uint16_t param_lock[DX_PARAM_LOCKS]; /* 4 lockable params */
    bool     has_lock[DX_PARAM_LOCKS];   /* which params are locked */
} seq_step_t;

/* ── Track pattern ───────────────────────────────── */
typedef struct {
    seq_step_t  steps[DX_MAX_STEPS];
    uint8_t     length;         /* 1-64 */
    uint8_t     engine_id;      /* which engine */
    uint8_t     voice_type;     /* voice within engine */
    engine_params_t base_params; /* default params (without locks) */
} seq_track_t;

/* ── Pattern slot ────────────────────────────────── */
typedef struct {
    seq_track_t tracks[DX_NUM_TRACKS];
    uint16_t    bpm;
} seq_pattern_t;

/* ── Song ────────────────────────────────────────── */
typedef struct {
    seq_pattern_t slots[DX_NUM_SLOTS];
    uint8_t       active_slot;      /* 0-3 = A/B/C/D */
    uint8_t       chain[DX_MAX_CHAIN];
    uint8_t       chain_length;
    bool          fill_active;
} seq_song_t;

/* ── Sequencer state ─────────────────────────────── */
typedef struct {
    seq_song_t  song;
    uint8_t     current_step;
    uint8_t     last_step;
    bool        playing;
    uint32_t    bar_count;      /* for conditions */
} seq_state_t;

extern seq_state_t dx_seq;

void    seq_init(void);
void    seq_process_triggers(void);
void    seq_start(void);
void    seq_stop(void);
void    seq_toggle_step(uint8_t track, uint8_t step);
void    seq_set_slot(uint8_t slot);
void    seq_clear_track(uint8_t track);
void    seq_clear_pattern(void);

/* Get current active pattern */
seq_pattern_t* seq_active_pattern(void);

#endif /* SEQUENCER_H */
