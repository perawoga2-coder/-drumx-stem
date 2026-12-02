/*
 * sample.h — Engine 5: SAMPLE player (CC0 WAV)
 * MPL-2.0
 */

#ifndef ENGINE_SAMPLE_H
#define ENGINE_SAMPLE_H

#include "engine.h"

#define DX_SAMPLE_SLOTS     16
#define DX_SAMPLE_MAX_LEN   8192  /* max samples per slot (mono 16-bit) */

/* Sample bank */
typedef struct {
    int16_t  data[DX_SAMPLE_MAX_LEN];
    uint16_t length;    /* actual length in samples */
    bool     loaded;
} sample_slot_t;

extern sample_slot_t dx_sample_bank[DX_SAMPLE_SLOTS];
extern const engine_t engine_sample;

#endif /* ENGINE_SAMPLE_H */
