/*
 * reverb.c — Algorithmic reverb (Schroeder/Moorer style)
 * MPL-2.0
 *
 * 4 parallel comb filters → 2 series allpass filters.
 * Simple but effective for drums.
 */

#include "reverb.h"
#include <string.h>

/* ── Comb filter delays (in samples, prime-ish) ──── */
#define COMB1_LEN   1117
#define COMB2_LEN   1277
#define COMB3_LEN   1427
#define COMB4_LEN   1583

/* ── Allpass delays ──────────────────────────────── */
#define AP1_LEN     337
#define AP2_LEN     571

/* ── Buffers ─────────────────────────────────────── */
static int16_t comb1_buf[COMB1_LEN], comb2_buf[COMB2_LEN];
static int16_t comb3_buf[COMB3_LEN], comb4_buf[COMB4_LEN];
static int16_t ap1_buf[AP1_LEN], ap2_buf[AP2_LEN];

static int comb1_pos, comb2_pos, comb3_pos, comb4_pos;
static int ap1_pos, ap2_pos;

static reverb_params_t rv_params;

/* ── Comb filter ─────────────────────────────────── */
static inline int32_t comb_process(int16_t *buf, int len, int *pos,
                                    int32_t input, int32_t feedback,
                                    int32_t damp)
{
    int32_t output = buf[*pos];

    /* Lowpass damping in feedback path */
    static int32_t damp_state = 0; /* shared — ok for mono */
    int32_t filtered = (output * (4096 - damp) + damp_state * damp) >> 12;
    damp_state = filtered;

    buf[*pos] = (int16_t)((input + (filtered * feedback >> 12)));
    *pos = (*pos + 1) % len;

    return output;
}

/* ── Allpass filter ──────────────────────────────── */
static inline int32_t allpass_process(int16_t *buf, int len, int *pos,
                                      int32_t input)
{
    int32_t delayed = buf[*pos];
    int32_t output = -input + delayed;
    buf[*pos] = (int16_t)(input + (delayed * 2048 >> 12)); /* g = 0.5 */
    *pos = (*pos + 1) % len;
    return output;
}

void reverb_init(void)
{
    memset(comb1_buf, 0, sizeof(comb1_buf));
    memset(comb2_buf, 0, sizeof(comb2_buf));
    memset(comb3_buf, 0, sizeof(comb3_buf));
    memset(comb4_buf, 0, sizeof(comb4_buf));
    memset(ap1_buf, 0, sizeof(ap1_buf));
    memset(ap2_buf, 0, sizeof(ap2_buf));
    comb1_pos = comb2_pos = comb3_pos = comb4_pos = 0;
    ap1_pos = ap2_pos = 0;

    rv_params = (reverb_params_t){
        .type = DX_REVERB_PLATE,
        .size = 2500, .decay = 2800,
        .damping = 2000, .mix = 1500
    };
}

void reverb_set(const reverb_params_t *p)
{
    rv_params = *p;
}

void reverb_process(sample_t *input, stereo_t *output, int len)
{
    int32_t feedback = 1500 + (rv_params.decay * 2000 / 4096); /* 1500-3500 */
    if (feedback > 3900) feedback = 3900; /* prevent blowup */
    int32_t damp = rv_params.damping;
    int32_t mix = rv_params.mix;

    for (int i = 0; i < len; i++) {
        int32_t in = input[i];

        /* 4 parallel comb filters */
        int32_t c1 = comb_process(comb1_buf, COMB1_LEN, &comb1_pos, in, feedback, damp);
        int32_t c2 = comb_process(comb2_buf, COMB2_LEN, &comb2_pos, in, feedback, damp);
        int32_t c3 = comb_process(comb3_buf, COMB3_LEN, &comb3_pos, in, feedback, damp);
        int32_t c4 = comb_process(comb4_buf, COMB4_LEN, &comb4_pos, in, feedback, damp);

        int32_t sum = (c1 + c2 + c3 + c4) >> 2;

        /* 2 series allpass filters */
        sum = allpass_process(ap1_buf, AP1_LEN, &ap1_pos, sum);
        sum = allpass_process(ap2_buf, AP2_LEN, &ap2_pos, sum);

        /* Clamp */
        if (sum > 32767) sum = 32767;
        if (sum < -32767) sum = -32767;

        /* Mix: pseudo-stereo (slight offset between L/R) */
        int32_t wet_l = sum;
        int32_t wet_r = (sum * 3 + c2) >> 2; /* slightly different */

        output[i].left  = (sample_t)((in * (4096 - mix) + wet_l * mix) >> 12);
        output[i].right = (sample_t)((in * (4096 - mix) + wet_r * mix) >> 12);
    }
}
