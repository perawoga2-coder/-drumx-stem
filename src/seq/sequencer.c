/*
 * sequencer.c — 64-step drum sequencer with parameter locks
 * MPL-2.0
 */

#include "sequencer.h"
#include <stdlib.h>

seq_state_t dx_seq;

/* ── Default kit: 808-style analog on all tracks ── */
static void load_default_kit(seq_pattern_t *pat)
{
    /* Track 0: Kick */
    pat->tracks[0].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[0].voice_type = DX_ANALOG_KICK;
    pat->tracks[0].length     = 16;
    pat->tracks[0].base_params = (engine_params_t){
        .tone = 1500, .decay = 2800, .snap = 2000,
        .noise = 0, .filter = 4095, .drive = 800
    };

    /* Track 1: Snare */
    pat->tracks[1].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[1].voice_type = DX_ANALOG_SNARE;
    pat->tracks[1].length     = 16;
    pat->tracks[1].base_params = (engine_params_t){
        .tone = 2000, .decay = 2000, .snap = 3000,
        .noise = 2500, .filter = 3000, .drive = 500
    };

    /* Track 2: Closed HiHat */
    pat->tracks[2].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[2].voice_type = DX_ANALOG_HIHAT_C;
    pat->tracks[2].length     = 16;
    pat->tracks[2].base_params = (engine_params_t){
        .tone = 3000, .decay = 800, .snap = 0,
        .noise = 2000, .filter = 3500, .drive = 0
    };

    /* Track 3: Open HiHat */
    pat->tracks[3].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[3].voice_type = DX_ANALOG_HIHAT_O;
    pat->tracks[3].length     = 16;
    pat->tracks[3].base_params = (engine_params_t){
        .tone = 3000, .decay = 2500, .snap = 0,
        .noise = 2000, .filter = 3500, .drive = 0
    };

    /* Track 4: Clap */
    pat->tracks[4].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[4].voice_type = DX_ANALOG_CLAP;
    pat->tracks[4].length     = 16;
    pat->tracks[4].base_params = (engine_params_t){
        .tone = 0, .decay = 2000, .snap = 0,
        .noise = 4095, .filter = 3000, .drive = 300
    };

    /* Track 5: Rimshot */
    pat->tracks[5].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[5].voice_type = DX_ANALOG_RIM;
    pat->tracks[5].length     = 16;
    pat->tracks[5].base_params = (engine_params_t){
        .tone = 2500, .decay = 1000, .snap = 4095,
        .noise = 0, .filter = 3500, .drive = 0
    };

    /* Track 6: Tom Low (texture placeholder for now) */
    pat->tracks[6].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[6].voice_type = DX_ANALOG_TOM_L;
    pat->tracks[6].length     = 16;
    pat->tracks[6].base_params = (engine_params_t){
        .tone = 1200, .decay = 2200, .snap = 1500,
        .noise = 500, .filter = 4095, .drive = 200
    };

    /* Track 7: SQR BASS (uses analog kick as placeholder) */
    pat->tracks[7].engine_id  = DX_ENGINE_ANALOG;
    pat->tracks[7].voice_type = DX_ANALOG_KICK;
    pat->tracks[7].length     = 16;
    pat->tracks[7].base_params = (engine_params_t){
        .tone = 800, .decay = 3500, .snap = 500,
        .noise = 0, .filter = 2000, .drive = 1500
    };
}

void seq_init(void)
{
    memset(&dx_seq, 0, sizeof(dx_seq));
    dx_seq.playing = false;
    dx_seq.current_step = 0;
    dx_seq.last_step = 255; /* invalid, forces first trigger */
    dx_seq.bar_count = 0;
    dx_seq.song.active_slot = 0;
    dx_seq.song.chain_length = 0;
    dx_seq.song.fill_active = false;

    /* Init all 4 slots with default kit */
    for (int s = 0; s < DX_NUM_SLOTS; s++) {
        dx_seq.song.slots[s].bpm = 130;
        load_default_kit(&dx_seq.song.slots[s]);
    }
}

seq_pattern_t* seq_active_pattern(void)
{
    return &dx_seq.song.slots[dx_seq.song.active_slot];
}

void seq_start(void)
{
    dx_seq.playing = true;
    dx_seq.current_step = 0;
    dx_seq.last_step = 255;
    dx_seq.bar_count = 0;
    clock_start();
}

void seq_stop(void)
{
    dx_seq.playing = false;
    clock_stop();
}

void seq_set_slot(uint8_t slot)
{
    if (slot >= DX_NUM_SLOTS) return;
    dx_seq.song.active_slot = slot;
}

/* ── Check step condition ────────────────────────── */
static bool check_condition(uint8_t cond, uint32_t bar)
{
    switch (cond) {
        case DX_COND_ALWAYS:    return true;
        case DX_COND_FILL:      return dx_seq.song.fill_active;
        case DX_COND_NOT_FILL:  return !dx_seq.song.fill_active;
        case DX_COND_1_OF_2:    return (bar % 2) == 0;
        case DX_COND_1_OF_3:    return (bar % 3) == 0;
        case DX_COND_1_OF_4:    return (bar % 4) == 0;
        default:                return true;
    }
}

void seq_process_triggers(void)
{
    if (!dx_seq.playing) return;
    if (!clock_consume_tick()) return;

    uint8_t step = clock_current_step();
    if (step == dx_seq.last_step) return; /* same step, skip */

    dx_seq.current_step = step;
    dx_seq.last_step = step;

    /* Track bar count (every 16 steps = 1 bar) */
    if (step == 0) dx_seq.bar_count++;

    seq_pattern_t *pat = seq_active_pattern();

    for (int t = 0; t < DX_NUM_TRACKS; t++) {
        seq_track_t *trk = &pat->tracks[t];
        uint8_t trk_step = step % trk->length;
        seq_step_t *s = &trk->steps[trk_step];

        /* Skip if no note on this step */
        if (s->velocity == 0) continue;

        /* Check probability */
        if (s->probability < 100) {
            uint8_t rnd = (uint8_t)(rand() % 100);
            if (rnd >= s->probability) continue;
        }

        /* Check condition */
        if (!check_condition(s->condition, dx_seq.bar_count)) continue;

        /* Build params: base + parameter locks */
        engine_params_t params = trk->base_params;
        if (s->has_lock[0]) params.tone   = s->param_lock[0];
        if (s->has_lock[1]) params.decay  = s->param_lock[1];
        if (s->has_lock[2]) params.filter = s->param_lock[2];
        if (s->has_lock[3]) params.drive  = s->param_lock[3];

        /* Trigger the voice */
        voice_trigger(t, trk->engine_id, trk->voice_type,
                      s->velocity, &params);

        /* TODO: handle ratchet (retrigger within step) */
        /* TODO: handle micro-timing offset */
    }
}

void seq_toggle_step(uint8_t track, uint8_t step)
{
    if (track >= DX_NUM_TRACKS || step >= DX_MAX_STEPS) return;

    seq_pattern_t *pat = seq_active_pattern();
    seq_step_t *s = &pat->tracks[track].steps[step];

    if (s->velocity > 0) {
        s->velocity = 0;    /* turn off */
    } else {
        s->velocity = 100;  /* turn on with default velocity */
        s->probability = 100;
        s->condition = DX_COND_ALWAYS;
        s->micro_timing = 0;
        s->ratchet = 0;
    }
}

void seq_clear_track(uint8_t track)
{
    if (track >= DX_NUM_TRACKS) return;
    seq_pattern_t *pat = seq_active_pattern();
    memset(pat->tracks[track].steps, 0,
           sizeof(pat->tracks[track].steps));
}

void seq_clear_pattern(void)
{
    seq_pattern_t *pat = seq_active_pattern();
    for (int t = 0; t < DX_NUM_TRACKS; t++) {
        memset(pat->tracks[t].steps, 0,
               sizeof(pat->tracks[t].steps));
    }
}
