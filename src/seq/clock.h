/*
 * clock.h — Tempo clock and sync
 * MPL-2.0
 */

#ifndef CLOCK_H
#define CLOCK_H

#include "../drumx.h"

/* Ticks per step (96 PPQN / 4 = 24 ticks per 16th note) */
#define DX_PPQN             96
#define DX_TICKS_PER_STEP   (DX_PPQN / 4)  /* 24 */

/* BPM presets */
typedef struct {
    const char *name;
    uint16_t   bpm;
    uint8_t    swing;   /* 50 = no swing, up to 75 */
} bpm_preset_t;

extern const bpm_preset_t dx_bpm_presets[];
extern const int dx_num_bpm_presets;

/* Clock state */
typedef struct {
    uint16_t bpm;
    uint8_t  swing;              /* 50-75 */
    bool     running;
    uint32_t tick;               /* current tick within pattern */
    uint32_t samples_per_tick;   /* derived from BPM */
    uint32_t sample_counter;     /* counts samples until next tick */
    bool     tick_flag;          /* set when a new tick occurs */
} clock_state_t;

extern clock_state_t dx_clock;

void     clock_init(uint16_t bpm);
void     clock_set_bpm(uint16_t bpm);
void     clock_start(void);
void     clock_stop(void);
void     clock_tick_block(int block_size);
bool     clock_consume_tick(void);
uint8_t  clock_current_step(void);

#endif /* CLOCK_H */
