/*
 * mixer.c — 8-channel mixer with volume, pan, mute/solo
 * MPL-2.0
 */

#include "mixer.h"
#include "../engine/engine.h"

mixer_state_t dx_mixer;

void mixer_init(void)
{
    memset(&dx_mixer, 0, sizeof(dx_mixer));

    for (int i = 0; i < DX_NUM_TRACKS; i++) {
        dx_mixer.channels[i].volume = 3200;  /* ~78% */
        dx_mixer.channels[i].pan = 0;        /* center */
        dx_mixer.channels[i].mute = false;
        dx_mixer.channels[i].solo = false;
        dx_mixer.channels[i].send_a = 0;
        dx_mixer.channels[i].send_b = 0;
    }

    dx_mixer.master.volume = 3800;
    dx_mixer.master.comp_threshold = 3000;
    dx_mixer.master.comp_ratio = 2048;  /* ~2:1 */
    dx_mixer.master.limiter_on = true;
    dx_mixer.any_solo = false;
}

/*
 * Process the mixed stereo bus:
 * Apply per-track volume/pan from voice_render_all,
 * then master volume + limiter.
 *
 * Note: In a full implementation, voice_render_all would
 * output per-track buffers and we'd mix them here with
 * individual volume/pan. For now we apply master processing
 * to the already-mixed bus.
 */
void mixer_process(stereo_block_t *bus)
{
    int32_t master_vol = dx_mixer.master.volume;

    for (int i = 0; i < DX_BLOCK_SIZE; i++) {
        /* Apply master volume */
        int32_t left  = ((int32_t)bus->buf[i].left  * master_vol) >> 12;
        int32_t right = ((int32_t)bus->buf[i].right * master_vol) >> 12;

        /* Simple limiter (hard clip at -0.3 dB ≈ 31000) */
        if (dx_mixer.master.limiter_on) {
            if (left  >  31000) left  =  31000;
            if (left  < -31000) left  = -31000;
            if (right >  31000) right =  31000;
            if (right < -31000) right = -31000;
        }

        bus->buf[i].left  = (sample_t)left;
        bus->buf[i].right = (sample_t)right;
    }
}

void mixer_set_volume(uint8_t ch, param_t vol)
{
    if (ch < DX_NUM_TRACKS) dx_mixer.channels[ch].volume = vol;
}

void mixer_set_pan(uint8_t ch, int16_t pan)
{
    if (ch < DX_NUM_TRACKS) {
        if (pan < -2048) pan = -2048;
        if (pan >  2048) pan =  2048;
        dx_mixer.channels[ch].pan = pan;
    }
}

void mixer_toggle_mute(uint8_t ch)
{
    if (ch < DX_NUM_TRACKS) {
        dx_mixer.channels[ch].mute = !dx_mixer.channels[ch].mute;
    }
}

void mixer_toggle_solo(uint8_t ch)
{
    if (ch < DX_NUM_TRACKS) {
        dx_mixer.channels[ch].solo = !dx_mixer.channels[ch].solo;

        /* Update any_solo cache */
        dx_mixer.any_solo = false;
        for (int i = 0; i < DX_NUM_TRACKS; i++) {
            if (dx_mixer.channels[i].solo) {
                dx_mixer.any_solo = true;
                break;
            }
        }
    }
}
