/*
 * filter.h — State Variable Filter (LP/HP/BP)
 * MPL-2.0
 */

#ifndef FX_FILTER_H
#define FX_FILTER_H

#include "../drumx.h"

#define DX_FILTER_LP    0
#define DX_FILTER_HP    1
#define DX_FILTER_BP    2

typedef struct {
    int32_t lp;
    int32_t bp;
} filter_state_t;

/* Process one sample, returns filtered output */
sample_t filter_process(sample_t input, uint8_t type,
                         param_t cutoff, param_t resonance,
                         filter_state_t *state);

/* Process a block */
void filter_process_block(sample_t *buf, int len, uint8_t type,
                           param_t cutoff, param_t resonance,
                           filter_state_t *state);

#endif /* FX_FILTER_H */
