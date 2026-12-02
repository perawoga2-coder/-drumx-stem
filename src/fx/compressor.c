/*
 * compressor.c — Bus compressor (feed-forward, RMS)
 * MPL-2.0
 *
 * Simple feed-forward compressor for the master bus.
 * Uses peak detection with attack/release smoothing.
 */

#include "compressor.h"

static compressor_params_t cp;
static int32_t env_level;    /* envelope follower state */

void compressor_init(void)
{
    cp = (compressor_params_t){
        .threshold = 2800,  /* ~-6 dB */
        .ratio     = 2048,  /* ~4:1 */
        .attack    = 500,   /* fast */
        .release   = 2000,  /* medium */
        .makeup    = 2048,  /* 0 dB */
    };
    env_level = 0;
}

void compressor_set(const compressor_params_t *p)
{
    cp = *p;
}

void compressor_process(stereo_block_t *bus)
{
    /* Convert params to working values */
    int32_t threshold = (cp.threshold * 32767) >> 12; /* in sample units */
    int32_t ratio_inv = 4096 - (cp.ratio * 3 / 4);   /* higher param = more compression */
    if (ratio_inv < 200) ratio_inv = 200;             /* max 20:1 */

    int32_t attack_coeff  = 4096 - (cp.attack >> 1);
    int32_t release_coeff = 4096 - (cp.release >> 3);

    int32_t makeup = 2048 + (cp.makeup >> 1); /* 1x to ~3x */

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Peak detection (max of L/R) */
        int32_t abs_l = bus->buf[i].left;
        if (abs_l < 0) abs_l = -abs_l;
        int32_t abs_r = bus->buf[i].right;
        if (abs_r < 0) abs_r = -abs_r;
        int32_t peak = (abs_l > abs_r) ? abs_l : abs_r;

        /* Envelope follower with attack/release */
        if (peak > env_level) {
            env_level = env_level + ((peak - env_level) * (4096 - attack_coeff) >> 12);
        } else {
            env_level = env_level + ((peak - env_level) * (4096 - release_coeff) >> 12);
        }

        /* Compute gain reduction */
        int32_t gain = 4096; /* unity */
        if (env_level > threshold && threshold > 0) {
            /* How far above threshold */
            int32_t over = env_level - threshold;
            /* Reduce by (1 - 1/ratio) of the overshoot */
            int32_t reduction = (over * (4096 - ratio_inv)) >> 12;
            /* New target level */
            int32_t target = threshold + (over * ratio_inv >> 12);
            if (env_level > 0) {
                gain = (target * 4096) / env_level;
            }
            (void)reduction; /* used implicitly through target */
        }

        /* Apply gain + makeup */
        int32_t out_l = ((int32_t)bus->buf[i].left  * gain >> 12) * makeup >> 11;
        int32_t out_r = ((int32_t)bus->buf[i].right * gain >> 12) * makeup >> 11;

        /* Hard limiter at -0.3 dB */
        if (out_l >  31000) out_l =  31000;
        if (out_l < -31000) out_l = -31000;
        if (out_r >  31000) out_r =  31000;
        if (out_r < -31000) out_r = -31000;

        bus->buf[i].left  = (sample_t)out_l;
        bus->buf[i].right = (sample_t)out_r;
    }
}
