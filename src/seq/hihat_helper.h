/*
 * hihat_helper.h — Generative hi-hat pattern assistant
 * MPL-2.0
 *
 * Activated by holding ARP for 5 seconds.
 */

#ifndef HIHAT_HELPER_H
#define HIHAT_HELPER_H

#include "../drumx.h"
#include "sequencer.h"

#define DX_HH_STYLE_DNB     0
#define DX_HH_STYLE_TECHNO  1
#define DX_HH_STYLE_PSY     2
#define DX_HH_STYLE_FREE    3

typedef struct {
    uint8_t  style;
    param_t  density;       /* sparse → dense */
    param_t  openness;      /* closed → open ratio */
    param_t  complexity;    /* simple → chaotic */
    param_t  vel_variance;  /* velocity randomness */
} hihat_params_t;

void hihat_helper_generate(seq_track_t *closed_track,
                            seq_track_t *open_track,
                            const hihat_params_t *params,
                            uint8_t length);

#endif /* HIHAT_HELPER_H */
