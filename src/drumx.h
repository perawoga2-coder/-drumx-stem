/*
 * drumx.h — Drum X firmware master header
 * MPL-2.0 | M-VAVE FM-1 custom drum machine firmware
 */

#ifndef DRUMX_H
#define DRUMX_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* ── Audio constants ─────────────────────────────── */
#define DX_SAMPLE_RATE      44100
#define DX_BLOCK_SIZE       64      /* samples per audio callback */
#define DX_NUM_TRACKS       8
#define DX_MAX_VOICES       8       /* polyphony (one per track) */

/* ── Sequencer constants ─────────────────────────── */
#define DX_MAX_STEPS        64
#define DX_NUM_SLOTS        4       /* pattern slots A/B/C/D */
#define DX_MAX_CHAIN        16      /* song chain length */
#define DX_PARAM_LOCKS      4       /* lockable params per step */

/* ── Engine IDs ──────────────────────────────────── */
#define DX_ENGINE_ANALOG    0
#define DX_ENGINE_FM        1
#define DX_ENGINE_NOISE     2
#define DX_ENGINE_PHYSICAL  3
#define DX_ENGINE_SAMPLE    4
#define DX_ENGINE_TEXTURE   5
#define DX_NUM_ENGINES      6

/* ── Track assignments (defaults) ────────────────── */
#define DX_TRACK_KICK       0
#define DX_TRACK_SNARE      1
#define DX_TRACK_HIHAT      2
#define DX_TRACK_PERC1      3
#define DX_TRACK_PERC2      4
#define DX_TRACK_PERC3      5
#define DX_TRACK_TEXTURE    6       /* ambient/drone layer */
#define DX_TRACK_BASS       7       /* SQR BASS default */

/* ── FX constants ────────────────────────────────── */
#define DX_FX_REVERB        0       /* Send A */
#define DX_FX_DELAY         1       /* Send B */

/* ── BPM range ───────────────────────────────────── */
#define DX_BPM_MIN          20
#define DX_BPM_MAX          300

/* ── UI pages ────────────────────────────────────── */
#define DX_PAGE_SEQ         0
#define DX_PAGE_KIT         1
#define DX_PAGE_FX          2
#define DX_PAGE_MIX         3
#define DX_PAGE_GLO         4
#define DX_PAGE_BPM         5

/* ── Fixed-point math (Q15 for audio) ────────────── */
typedef int16_t  sample_t;          /* 16-bit signed audio sample */
typedef int32_t  sample32_t;        /* 32-bit accumulator */
typedef uint16_t param_t;           /* 0-4095 parameter value (12-bit) */

/* ── Stereo sample pair ──────────────────────────── */
typedef struct {
    sample_t left;
    sample_t right;
} stereo_t;

/* ── Audio block (one track, one render call) ────── */
typedef struct {
    sample_t buf[DX_BLOCK_SIZE];
} audio_block_t;

/* ── Stereo audio block ──────────────────────────── */
typedef struct {
    stereo_t buf[DX_BLOCK_SIZE];
} stereo_block_t;

#endif /* DRUMX_H */
