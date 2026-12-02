/*
 * reverb.h — Reverb effect (Send A)
 * MPL-2.0
 */

#ifndef FX_REVERB_H
#define FX_REVERB_H

#include "../drumx.h"

#define DX_REVERB_PLATE     0
#define DX_REVERB_HALL      1
#define DX_REVERB_SHIMMER   2

typedef struct {
    uint8_t  type;      /* plate/hall/shimmer */
    param_t  size;      /* room size */
    param_t  decay;     /* RT60 */
    param_t  damping;   /* high-freq absorption */
    param_t  mix;       /* dry/wet 0-4095 */
} reverb_params_t;

void reverb_init(void);
void reverb_set(const reverb_params_t *p);
void reverb_process(sample_t *input, stereo_t *output, int len);

#endif /* FX_REVERB_H */
