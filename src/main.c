/*
 * main.c — Drum X firmware entry point
 * MPL-2.0 | M-VAVE FM-1
 *
 * This is the top-level file. It initializes all subsystems
 * and runs the main loop (UI + controls). Audio rendering
 * happens in the I2S interrupt callback.
 */

#include "drumx.h"
#include "engine/engine.h"
#include "seq/sequencer.h"
#include "seq/clock.h"
#include "mixer/mixer.h"

/* ── Forward declarations for HAL (platform-specific) ── */
extern void hal_init(void);
extern void hal_display_init(void);
extern void hal_audio_start(void);
extern void hal_controls_scan(void);
extern void hal_display_update(void);

/* ── Global state ────────────────────────────────── */
static volatile bool g_audio_ready = false;

/*
 * Audio callback — called by I2S interrupt at 44100 Hz
 * in blocks of DX_BLOCK_SIZE samples.
 *
 * This is the real-time audio path. No allocation,
 * no blocking, no printf.
 */
void audio_callback(stereo_block_t *output)
{
    /* 1. Advance clock / sequencer */
    clock_tick_block(DX_BLOCK_SIZE);

    /* 2. Process sequencer triggers */
    seq_process_triggers();

    /* 3. Render all active voices */
    voice_render_all(output);

    /* 4. Apply mixer (volume, pan, sends) */
    mixer_process(output);
}

/*
 * Main entry point
 */
int main(void)
{
    /* ── Layer 0: Hardware init ──────────────────── */
    hal_init();
    hal_display_init();

    /* ── Layer 1: Clock ─────────────────────────── */
    clock_init(130);    /* default 130 BPM */

    /* ── Layer 2-3: Engines ─────────────────────── */
    engines_init();

    /* ── Layer 4: Sequencer ─────────────────────── */
    seq_init();

    /* ── Layer 5: Mixer ─────────────────────────── */
    mixer_init();

    /* ── Start audio ────────────────────────────── */
    hal_audio_start();
    g_audio_ready = true;

    /* ── Main loop (non-realtime) ────────────────── */
    while (1) {
        /* Scan buttons and knobs */
        hal_controls_scan();

        /* Update display */
        hal_display_update();
    }

    return 0;
}
