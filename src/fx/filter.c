/*
 * filter.c — SVF (State Variable Filter)
 * MPL-2.0
 */

#include "filter.h"

sample_t filter_process(sample_t input, uint8_t type,
                         param_t cutoff, param_t resonance,
                         filter_state_t *state)
{
    int32_t f = cutoff >> 1;         /* frequency coefficient */
    int32_t q = 4096 - resonance;    /* damping (inverse of resonance) */
    if (q < 256) q = 256;            /* prevent self-oscillation blowup */

    int32_t hp = (int32_t)input - state->lp - (state->bp * q >> 12);
    state->bp += (f * hp) >> 12;
    state->lp += (f * state->bp) >> 12;

    int32_t out;
    switch (type) {
        case DX_FILTER_LP: out = state->lp; break;
        case DX_FILTER_HP: out = hp;        break;
        case DX_FILTER_BP: out = state->bp; break;
        default:           out = state->lp; break;
    }

    if (out > 32767) out = 32767;
    if (out < -32767) out = -32767;
    return (sample_t)out;
}

void filter_process_block(sample_t *buf, int len, uint8_t type,
                           param_t cutoff, param_t resonance,
                           filter_state_t *state)
{
    for (int i = 0; i < len; i++) {
        buf[i] = filter_process(buf[i], type, cutoff, resonance, state);
    }
}
