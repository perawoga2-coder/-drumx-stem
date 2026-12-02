/*
 * delay.c — Stereo delay (tape / ping-pong / dub)
 * MPL-2.0
 */

#include "delay.h"
#include <string.h>

static int16_t delay_buf_l[DX_DELAY_MAX_LEN];
static int16_t delay_buf_r[DX_DELAY_MAX_LEN];
static int delay_write_pos;
static int32_t fb_filter_l, fb_filter_r; /* feedback LP state */

static delay_params_t dl_params;

void delay_init(void)
{
    memset(delay_buf_l, 0, sizeof(delay_buf_l));
    memset(delay_buf_r, 0, sizeof(delay_buf_r));
    delay_write_pos = 0;
    fb_filter_l = fb_filter_r = 0;

    dl_params = (delay_params_t){
        .type = DX_DELAY_TAPE,
        .time = 2048, .feedback = 1800,
        .filter = 2500, .mix = 1200
    };
}

void delay_set(const delay_params_t *p)
{
    dl_params = *p;
}

void delay_process(sample_t *input, stereo_t *output, int len)
{
    /* Delay time in samples (50ms to 500ms) */
    int32_t delay_len = 2205 + (dl_params.time * (DX_DELAY_MAX_LEN - 2205) / 4096);
    if (delay_len >= DX_DELAY_MAX_LEN) delay_len = DX_DELAY_MAX_LEN - 1;

    int32_t feedback = dl_params.feedback;
    if (feedback > 3800) feedback = 3800; /* safety */
    int32_t filt = dl_params.filter;
    int32_t mix = dl_params.mix;
    bool pingpong = (dl_params.type == DX_DELAY_PINGPONG);
    bool dub = (dl_params.type == DX_DELAY_DUB);

    /* Dub = higher feedback + more filter */
    if (dub) {
        feedback = feedback + 400;
        if (feedback > 3900) feedback = 3900;
        filt = filt * 3 / 4; /* darker */
    }

    for (int i = 0; i < len; i++) {
        int32_t in = input[i];

        /* Read from delay buffer */
        int read_pos = delay_write_pos - delay_len;
        if (read_pos < 0) read_pos += DX_DELAY_MAX_LEN;

        int32_t tap_l = delay_buf_l[read_pos];
        int32_t tap_r = delay_buf_r[read_pos];

        /* Feedback LP filter (darkening) */
        fb_filter_l = (tap_l * (4096 - filt) + fb_filter_l * filt) >> 12;
        fb_filter_r = (tap_r * (4096 - filt) + fb_filter_r * filt) >> 12;

        int32_t fb_l = (fb_filter_l * feedback) >> 12;
        int32_t fb_r = (fb_filter_r * feedback) >> 12;

        /* Write into delay buffer */
        if (pingpong) {
            /* Ping-pong: input goes to L, feedback crosses L↔R */
            delay_buf_l[delay_write_pos] = (int16_t)(in + fb_r);
            delay_buf_r[delay_write_pos] = (int16_t)(fb_l);
        } else {
            /* Stereo delay (same on both) */
            delay_buf_l[delay_write_pos] = (int16_t)(in + fb_l);
            delay_buf_r[delay_write_pos] = (int16_t)(in + fb_r);
        }

        delay_write_pos = (delay_write_pos + 1) % DX_DELAY_MAX_LEN;

        /* Mix */
        output[i].left  = (sample_t)((in * (4096 - mix) + tap_l * mix) >> 12);
        output[i].right = (sample_t)((in * (4096 - mix) + tap_r * mix) >> 12);
    }
}
