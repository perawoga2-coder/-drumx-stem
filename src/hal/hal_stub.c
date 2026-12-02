/*
 * hal_stub.c — HAL stubs for building without felucca-bsp
 * MPL-2.0
 *
 * These are placeholder implementations so the firmware
 * compiles and links without the BSP. On a real FM-1,
 * these are replaced by felucca-bsp functions.
 *
 * Also used by the browser emulator (compiled to WASM).
 */

#include "../drumx.h"
#include "../engine/engine.h"
#include "../seq/sequencer.h"
#include "../mixer/mixer.h"

/* ── Forward declaration ─────────────────────────── */
extern void audio_callback(stereo_block_t *output);

/* ── HAL: Hardware init ──────────────────────────── */
void hal_init(void)
{
    /* On real FM-1: init clocks, GPIO, power management */
    /* Stub: nothing to do */
}

/* ── HAL: Display ────────────────────────────────── */
void hal_display_init(void)
{
    /* On real FM-1: init SPI, OLED 128x64 */
}

void hal_display_update(void)
{
    /* On real FM-1: render current page to OLED */
}

/* ── HAL: Audio ──────────────────────────────────── */
static volatile int audio_running = 0;

void hal_audio_start(void)
{
    /* On real FM-1: configure I2S at 44100 Hz,
     * register audio_callback as the DMA interrupt handler */
    audio_running = 1;
}

/*
 * Simulated audio tick — call this from a timer or main loop
 * to generate audio blocks (for testing without hardware).
 */
void hal_audio_tick(void)
{
    if (!audio_running) return;

    stereo_block_t output;
    audio_callback(&output);

    /* On real FM-1: output goes to I2S DMA buffer */
    /* Stub: discard (or write to file for testing) */
    (void)output;
}

/* ── HAL: Controls ───────────────────────────────── */

/* Button state */
static uint32_t button_state = 0;
static int16_t  knob_values[4] = {2048, 2048, 2048, 2048};

void hal_controls_scan(void)
{
    /* On real FM-1: scan button matrix, read ADC for knobs */
    /* Stub: buttons and knobs stay at defaults */
}

/* API for UI code to read controls */
int hal_button_pressed(int button_id)
{
    return (button_state >> button_id) & 1;
}

int hal_button_held(int button_id, int ms)
{
    /* On real FM-1: check if button held for N milliseconds */
    (void)button_id;
    (void)ms;
    return 0;
}

int16_t hal_knob_read(int knob_id)
{
    if (knob_id < 0 || knob_id > 3) return 2048;
    return knob_values[knob_id];
}

/* ── HAL: USB ────────────────────────────────────── */
void hal_usb_init(void)
{
    /* On real FM-1: init USB-C as audio + MIDI device */
}

void hal_usb_midi_send(uint8_t *data, int len)
{
    /* On real FM-1: send MIDI bytes over USB */
    (void)data;
    (void)len;
}

/* ── HAL: Flash storage ──────────────────────────── */
int hal_flash_read(uint32_t addr, void *buf, int len)
{
    /* On real FM-1: read from SPI flash */
    (void)addr;
    (void)buf;
    (void)len;
    return 0;
}

int hal_flash_write(uint32_t addr, const void *buf, int len)
{
    /* On real FM-1: write to SPI flash (erase + program) */
    (void)addr;
    (void)buf;
    (void)len;
    return 0;
}

/* ── Startup (bare metal) ────────────────────────── */
void Reset_Handler(void)
{
    /* Zero BSS */
    extern uint32_t _sbss, _ebss;
    uint32_t *p = &_sbss;
    while (p < &_ebss) *p++ = 0;

    /* Copy initialized data from flash to SRAM */
    extern uint32_t _sdata, _edata, _sidata;
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;

    /* Call main */
    extern int main(void);
    main();

    /* Should never reach here */
    while (1) {}
}

/* Weak default for interrupt vector table */
void Default_Handler(void) { while (1) {} }
void NMI_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)   __attribute__((weak, alias("Default_Handler")));
