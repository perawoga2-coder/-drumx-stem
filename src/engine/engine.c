/*
 * engine.c — Engine registry and voice pool
 * MPL-2.0
 */

#include "engine.h"
#include "analog.h"
#include "fm_drum.h"
#include "noise.h"
#include "physical.h"
#include "sample.h"
#include "texture.h"

/* ── Engine registry — all 6 engines ─────────────── */
const engine_t *dx_engines[DX_NUM_ENGINES] = {
    &engine_analog,     /* 0: ANALOG   — 808/909 style */
    &engine_fm_drum,    /* 1: FM       — DX/Machinedrum EFM */
    &engine_noise,      /* 2: NOISE    — metallic hats/cymbals */
    &engine_physical,   /* 3: PHYSICAL — modal percussion */
    &engine_sample,     /* 4: SAMPLE   — CC0 WAV player */
    &engine_texture,    /* 5: TEXTURE  — ambient/drone */
};

/* ── Voice pool — one voice per track ────────────── */
voice_t dx_voices[DX_NUM_TRACKS];

void engines_init(void)
{
    memset(dx_voices, 0, sizeof(dx_voices));

    for (int i = 0; i < DX_NUM_ENGINES; i++) {
        if (dx_engines[i] && dx_engines[i]->init) {
            dx_engines[i]->init();
        }
    }
}

void voice_trigger(uint8_t track, uint8_t engine_id,
                   uint8_t voice_type, uint8_t velocity,
                   const engine_params_t *params)
{
    if (track >= DX_NUM_TRACKS) return;
    if (engine_id >= DX_NUM_ENGINES) return;

    const engine_t *eng = dx_engines[engine_id];
    if (!eng || !eng->trigger) return;

    voice_t *v = &dx_voices[track];
    v->active = true;
    v->engine_id = engine_id;
    v->voice_type = voice_type;
    v->velocity = velocity;
    v->tick = 0;

    eng->trigger(v, voice_type, velocity, params);
}

void voice_render_all(stereo_block_t *out)
{
    /* Clear output */
    memset(out, 0, sizeof(stereo_block_t));

    audio_block_t track_buf;

    for (int t = 0; t < DX_NUM_TRACKS; t++) {
        voice_t *v = &dx_voices[t];
        if (!v->active) continue;

        const engine_t *eng = dx_engines[v->engine_id];
        if (!eng || !eng->render) continue;

        memset(&track_buf, 0, sizeof(track_buf));
        eng->render(v, &track_buf);

        /* Mix into stereo output (center pan for now) */
        for (int i = 0; i < DX_BLOCK_SIZE; i++) {
            out->buf[i].left  += track_buf.buf[i];
            out->buf[i].right += track_buf.buf[i];
        }
    }
}
