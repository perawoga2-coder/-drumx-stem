/*
 * delay.h — Delay effect (Send B)
 * MPL-2.0
 */

#ifndef FX_DELAY_H
#define FX_DELAY_H

#include "../drumx.h"

#define DX_DELAY_TAPE       0
#define DX_DELAY_PINGPONG   1
#define DX_DELAY_DUB        2

#define DX_DELAY_MAX_LEN    11025  /* 0.25s at 44100 Hz — fits SRAM */

typedef struct {
    uint8_t  type;
    param_t  time;      /* 0-4095 maps to delay length */
    param_t  feedback;  /* 0-4095 */
    param_t  filter;    /* LP in feedback path */
    param_t  mix;       /* dry/wet */
} delay_params_t;

void delay_init(void);
void delay_set(const delay_params_t *p);
void delay_process(sample_t *input, stereo_t *output, int len);

#endif /* FX_DELAY_H */
