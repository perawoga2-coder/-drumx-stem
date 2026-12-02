/*
 * mixer.h — 8-channel mixer + master bus
 * MPL-2.0
 */

#ifndef MIXER_H
#define MIXER_H

#include "../drumx.h"

/* ── Channel strip ───────────────────────────────── */
typedef struct {
    param_t  volume;    /* 0-4095 */
    int16_t  pan;       /* -2048 (L) to +2048 (R), 0 = center */
    bool     mute;
    bool     solo;
    param_t  send_a;    /* reverb send 0-4095 */
    param_t  send_b;    /* delay send 0-4095 */
} mixer_channel_t;

/* ── Master bus ──────────────────────────────────── */
typedef struct {
    param_t  volume;    /* master volume 0-4095 */
    param_t  comp_threshold;
    param_t  comp_ratio;
    bool     limiter_on;
} mixer_master_t;

/* ── Mixer state ─────────────────────────────────── */
typedef struct {
    mixer_channel_t channels[DX_NUM_TRACKS];
    mixer_master_t  master;
    bool            any_solo;   /* cached: is any track soloed? */
} mixer_state_t;

extern mixer_state_t dx_mixer;

void mixer_init(void);
void mixer_process(stereo_block_t *bus);
void mixer_set_volume(uint8_t ch, param_t vol);
void mixer_set_pan(uint8_t ch, int16_t pan);
void mixer_toggle_mute(uint8_t ch);
void mixer_toggle_solo(uint8_t ch);

#endif /* MIXER_H */
