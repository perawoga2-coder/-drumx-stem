/*
 * compressor.h — Bus compressor + limiter
 * MPL-2.0
 */

#ifndef FX_COMPRESSOR_H
#define FX_COMPRESSOR_H

#include "../drumx.h"

typedef struct {
    param_t  threshold;  /* 0-4095, maps to dB */
    param_t  ratio;      /* 0-4095, maps to 1:1 → 20:1 */
    param_t  attack;     /* 0-4095, maps to 0.1ms → 50ms */
    param_t  release;    /* 0-4095, maps to 10ms → 500ms */
    param_t  makeup;     /* output gain 0-4095 */
} compressor_params_t;

void compressor_init(void);
void compressor_set(const compressor_params_t *p);
void compressor_process(stereo_block_t *bus);

#endif /* FX_COMPRESSOR_H */
