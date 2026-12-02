/*
 * fm1_app.ld — Linker script for FM-1 application firmware
 * MPL-2.0
 *
 * Memory map for the WL80 SoC (M-VAVE FM-1):
 * - Flash: application slot (~448 KB)
 * - SRAM: 256 KB
 *
 * The bootloader (WL80UBOOT) loads the app from flash
 * to RAM and jumps to the entry point.
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08010000, LENGTH = 448K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 256K
}

/* Entry point */
ENTRY(Reset_Handler)

SECTIONS
{
    /* Code and read-only data */
    .text :
    {
        _stext = .;
        KEEP(*(.isr_vector))
        KEEP(*(.reset_handler))
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Initialized data (copied from flash to SRAM) */
    .data :
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT > FLASH

    _sidata = LOADADDR(.data);

    /* Zero-initialized data */
    .bss (NOLOAD) :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM

    /* Audio buffers (placed at end of SRAM) */
    .audio_buffers (NOLOAD) :
    {
        . = ALIGN(8);
        _saudio = .;
        *(.audio_buffers*)
        . = ALIGN(8);
        _eaudio = .;
    } > SRAM

    /* Stack */
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);

    /* Heap (between BSS end and stack) */
    _sheap = _ebss;
    _eheap = _estack - 4096;  /* 4 KB stack */
}
