/*
 * clock.c — Tempo clock
 * MPL-2.0
 */

#include "clock.h"

/* ── BPM Presets ─────────────────────────────────── */
const bpm_preset_t dx_bpm_presets[] = {
    { "PSY AMB S",   90, 50 },  /* Psy Ambient Slow */
    { "PSY AMB M",  110, 50 },  /* Psy Ambient Mid */
    { "DARK AMB",    70, 50 },  /* Dark Ambient */
    { "DOWNTEMPO",  100, 55 },
    { "TECHNO",     130, 50 },
    { "HARD TECH",  145, 50 },
    { "PSYTRANCE",  142, 50 },
    { "FAST PSY",   150, 50 },
    { "DnB",        174, 50 },
    { "FAST DnB",   180, 50 },
};

const int dx_num_bpm_presets = sizeof(dx_bpm_presets)
                             / sizeof(dx_bpm_presets[0]);

/* ── Clock state ─────────────────────────────────── */
clock_state_t dx_clock;

static void recalc_samples_per_tick(void)
{
    /*
     * samples_per_tick = sample_rate / (bpm * ppqn / 60)
     *                  = 44100 * 60 / (bpm * 96)
     */
    dx_clock.samples_per_tick = (DX_SAMPLE_RATE * 60)
                              / (dx_clock.bpm * DX_PPQN);
}

void clock_init(uint16_t bpm)
{
    memset(&dx_clock, 0, sizeof(dx_clock));
    dx_clock.bpm = bpm;
    dx_clock.swing = 50;
    dx_clock.running = false;
    dx_clock.tick = 0;
    dx_clock.sample_counter = 0;
    dx_clock.tick_flag = false;
    recalc_samples_per_tick();
}

void clock_set_bpm(uint16_t bpm)
{
    if (bpm < DX_BPM_MIN) bpm = DX_BPM_MIN;
    if (bpm > DX_BPM_MAX) bpm = DX_BPM_MAX;
    dx_clock.bpm = bpm;
    recalc_samples_per_tick();
}

void clock_start(void)
{
    dx_clock.running = true;
    dx_clock.tick = 0;
    dx_clock.sample_counter = 0;
}

void clock_stop(void)
{
    dx_clock.running = false;
}

void clock_tick_block(int block_size)
{
    if (!dx_clock.running) return;

    for (int i = 0; i < block_size; i++) {
        dx_clock.sample_counter++;
        if (dx_clock.sample_counter >= dx_clock.samples_per_tick) {
            dx_clock.sample_counter = 0;
            dx_clock.tick++;
            dx_clock.tick_flag = true;
        }
    }
}

bool clock_consume_tick(void)
{
    if (dx_clock.tick_flag) {
        dx_clock.tick_flag = false;
        return true;
    }
    return false;
}

uint8_t clock_current_step(void)
{
    /* Convert tick to step (24 ticks per step) */
    return (uint8_t)((dx_clock.tick / DX_TICKS_PER_STEP) % DX_MAX_STEPS);
}
