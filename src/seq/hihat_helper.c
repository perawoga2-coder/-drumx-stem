/*
 * hihat_helper.c — Generative hi-hat patterns
 * MPL-2.0
 *
 * Generates musically useful hi-hat patterns in 4 styles:
 * DnB, Techno, Psy, Free (generative/random).
 */

#include "hihat_helper.h"
#include <stdlib.h>

/* ── Helper: random in range ─────────────────────── */
static uint8_t rnd_range(uint8_t lo, uint8_t hi)
{
    return lo + (rand() % (hi - lo + 1));
}

static bool rnd_chance(int pct)
{
    return (rand() % 100) < pct;
}

/* ── Clear both tracks ───────────────────────────── */
static void clear_tracks(seq_track_t *c, seq_track_t *o, uint8_t len)
{
    for (int i = 0; i < len; i++) {
        c->steps[i].velocity = 0;
        o->steps[i].velocity = 0;
    }
}

/* ── DnB style: fast offbeat hats with ghost notes ── */
static void gen_dnb(seq_track_t *closed, seq_track_t *open,
                     const hihat_params_t *p, uint8_t len)
{
    int density = p->density * 100 / 4096;   /* 0-100% */
    int open_pct = p->openness * 100 / 4096;
    int complex_pct = p->complexity * 100 / 4096;
    int vel_var = p->vel_variance * 40 / 4096; /* 0-40 */

    for (int i = 0; i < len; i++) {
        bool place = false;
        uint8_t vel = 100;

        /* Core pattern: offbeats (steps 1,3,5,7...) always */
        if (i % 2 == 1) {
            place = true;
            vel = rnd_range(90 - vel_var, 110);
        }
        /* Ghost notes on 16ths based on density */
        else if (density > 50 && rnd_chance(density - 30)) {
            place = true;
            vel = rnd_range(40, 70); /* quiet ghosts */
        }
        /* Complexity adds extra hits */
        if (!place && complex_pct > 60 && rnd_chance(complex_pct - 40)) {
            place = true;
            vel = rnd_range(50, 80);
        }

        if (place) {
            if (vel > 127) vel = 127;
            if (vel < 1) vel = 1;

            /* Open hat on some offbeats */
            if (i % 2 == 1 && rnd_chance(open_pct)) {
                open->steps[i].velocity = vel;
                open->steps[i].probability = 100;
                open->steps[i].condition = DX_COND_ALWAYS;
            } else {
                closed->steps[i].velocity = vel;
                closed->steps[i].probability = 100;
                closed->steps[i].condition = DX_COND_ALWAYS;
            }
        }
    }
}

/* ── Techno: 16th-note closed hats with accent ───── */
static void gen_techno(seq_track_t *closed, seq_track_t *open,
                        const hihat_params_t *p, uint8_t len)
{
    int density = p->density * 100 / 4096;
    int open_pct = p->openness * 100 / 4096;
    int vel_var = p->vel_variance * 30 / 4096;

    for (int i = 0; i < len; i++) {
        bool place = false;
        uint8_t vel;

        /* Straight 16ths up to density threshold */
        if (density > 80) {
            /* Full 16ths */
            place = true;
        } else if (density > 50) {
            /* 8ths + some 16ths */
            place = (i % 2 == 0) || rnd_chance(density - 30);
        } else {
            /* Quarter notes + some 8ths */
            place = (i % 4 == 0) || (i % 2 == 0 && rnd_chance(density));
        }

        if (!place) continue;

        /* Accent on downbeats */
        if (i % 4 == 0) vel = rnd_range(100 - vel_var, 120);
        else if (i % 2 == 0) vel = rnd_range(80 - vel_var, 95);
        else vel = rnd_range(60 - vel_var, 80);

        if (vel > 127) vel = 127;
        if (vel < 1) vel = 1;

        /* Open hat on offbeat before downbeat */
        if ((i % 4 == 3 || i % 8 == 7) && rnd_chance(open_pct)) {
            open->steps[i].velocity = vel;
            open->steps[i].probability = 100;
            open->steps[i].condition = DX_COND_ALWAYS;
        } else {
            closed->steps[i].velocity = vel;
            closed->steps[i].probability = 100;
            closed->steps[i].condition = DX_COND_ALWAYS;
        }
    }
}

/* ── Psy: rolling 16ths with open on offbeats ────── */
static void gen_psy(seq_track_t *closed, seq_track_t *open,
                     const hihat_params_t *p, uint8_t len)
{
    int open_pct = p->openness * 100 / 4096;
    int complex_pct = p->complexity * 100 / 4096;
    int vel_var = p->vel_variance * 25 / 4096;

    for (int i = 0; i < len; i++) {
        uint8_t vel;

        /* Psy = all 16ths, accented on offbeats */
        if (i % 2 == 1) {
            vel = rnd_range(95 - vel_var, 115); /* offbeat accent */
        } else {
            vel = rnd_range(70 - vel_var, 85);
        }

        if (vel > 127) vel = 127;
        if (vel < 1) vel = 1;

        /* Open hat on offbeats */
        if (i % 2 == 1 && rnd_chance(open_pct)) {
            open->steps[i].velocity = vel;
            open->steps[i].probability = 100;
        } else {
            closed->steps[i].velocity = vel;
            closed->steps[i].probability = 100;
        }

        /* Complexity: add ratchets */
        if (complex_pct > 50 && i % 4 == 3 && rnd_chance(complex_pct - 30)) {
            closed->steps[i].ratchet = rnd_range(2, 3);
        }

        closed->steps[i].condition = DX_COND_ALWAYS;
        open->steps[i].condition = DX_COND_ALWAYS;
    }
}

/* ── Free / Generative: probability-based chaos ──── */
static void gen_free(seq_track_t *closed, seq_track_t *open,
                      const hihat_params_t *p, uint8_t len)
{
    int density = p->density * 100 / 4096;
    int open_pct = p->openness * 100 / 4096;
    int complex_pct = p->complexity * 100 / 4096;
    int vel_var = p->vel_variance * 50 / 4096;

    for (int i = 0; i < len; i++) {
        if (!rnd_chance(density)) continue;

        uint8_t vel = rnd_range(40 - vel_var, 120);
        if (vel > 127) vel = 127;
        if (vel < 1) vel = 1;

        /* Probability per step (not always 100%) */
        uint8_t prob = rnd_range(60, 100);
        if (complex_pct < 30) prob = 100; /* low complexity = deterministic */

        if (rnd_chance(open_pct)) {
            open->steps[i].velocity = vel;
            open->steps[i].probability = prob;
        } else {
            closed->steps[i].velocity = vel;
            closed->steps[i].probability = prob;
        }

        /* Random ratchets */
        if (complex_pct > 70 && rnd_chance(20)) {
            closed->steps[i].ratchet = rnd_range(2, 4);
        }

        /* Random conditions */
        if (complex_pct > 80 && rnd_chance(15)) {
            closed->steps[i].condition = rnd_range(DX_COND_1_OF_2, DX_COND_1_OF_4);
        } else {
            closed->steps[i].condition = DX_COND_ALWAYS;
        }
        open->steps[i].condition = DX_COND_ALWAYS;
    }
}

/* ── Main entry point ────────────────────────────── */
void hihat_helper_generate(seq_track_t *closed_track,
                            seq_track_t *open_track,
                            const hihat_params_t *params,
                            uint8_t length)
{
    if (length > DX_MAX_STEPS) length = DX_MAX_STEPS;

    clear_tracks(closed_track, open_track, length);

    switch (params->style) {
        case DX_HH_STYLE_DNB:
            gen_dnb(closed_track, open_track, params, length);
            break;
        case DX_HH_STYLE_TECHNO:
            gen_techno(closed_track, open_track, params, length);
            break;
        case DX_HH_STYLE_PSY:
            gen_psy(closed_track, open_track, params, length);
            break;
        case DX_HH_STYLE_FREE:
        default:
            gen_free(closed_track, open_track, params, length);
            break;
    }
}
