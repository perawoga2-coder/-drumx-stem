#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Drumx stem's own synthesized sounds (Maker Hip). Written from scratch: no sample, no preset and no code of another
# firmware. The sounds it makes are CC0 1.0. It uses the building blocks of tools/make_drumx_kit.py (Maker Hip's, CC0).
"""Drumx stem's kit for psytrance, hard psychedelic ambient, techno and hard techno: 22 050 Hz mono WAV files.

    tools/make_stem_kit.py OUTDIR

The same files come out every time (fixed noise seeds). tools/make_sounds.py then cuts, levels and stores them
(tools/stem_sounds.json names each one).

Loudness: every sound is levelled to the same loudness by make_sounds.py, but a sound whose peak is far above its body
(a thin hat, a click) is turned down to keep its peak, and then sounds quiet. The hats and claps here are made dense
(soft clipping before their envelope) so that they reach the loudness without being turned down."""
import os, sys, wave
import numpy as np
from scipy import signal

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_drumx_kit import (SR, RNG_SEED, t_axis, env, sweep, noise, bp, hp, lp, drive, norm, kick, metal, saw_stack,
                            BASS_HZ, write)

SEED = RNG_SEED + 1000


def rng(k):
    return np.random.default_rng(SEED + k)


# ---------------------------------------------------------------- kicks
def rumble_kick(secs=0.9):
    """a techno kick with its rumble: the kick, then a low, dark, smeared tail (the kick's body through a short
    feedback delay, low-passed and driven)"""
    k = kick(0.45, 150, 46, 0.030, 0.32, 0.15, 1.8)
    x = np.zeros(int(secs * SR))
    x[:len(k)] += k
    tail = np.zeros_like(x)
    d = int(0.055 * SR)
    for i in range(1, 9):
        a = 0.55 ** i
        tail[i * d:] += a * x[:len(x) - i * d]
    tail = lp(drive(lp(tail, 160), 2.5), 140)
    t = t_axis(secs)
    return norm(x + 0.9 * tail * env(t, secs, 0.0))


def dist_kick():
    """hard techno: a short kick driven hard, then low-passed so the distortion stays thick, not fizzy"""
    k = kick(0.40, 190, 48, 0.020, 0.30, 0.30, 1.0)
    return norm(lp(drive(k, 7.0), 3500))


def kicks():
    return {
        "psy_kick2": kick(0.30, 210, 52, 0.018, 0.22, 0.30, 1.6),     # full-on: short, tight, clicky
        "dark_kick": kick(0.35, 150, 42, 0.022, 0.26, 0.22, 2.4),      # darker and lower, more drive
        "tech_kick": kick(0.45, 140, 47, 0.034, 0.36, 0.12, 2.0),      # techno: a long thick body
        "rumble_kick": rumble_kick(),
        "dist_kick": dist_kick(),
    }


# ---------------------------------------------------------------- claps, snares
def dense_clap(secs, tail, seed, drv, bursts=(0.0, 0.010, 0.021, 0.033)):
    t = t_axis(secs)
    n = drive(bp(noise(len(t), rng(seed)), 900, 5200), 3.0)
    x = np.zeros(len(t))
    for i, b in enumerate(bursts):
        last = i == len(bursts) - 1
        e = env(np.maximum(0.0, t - b), tail if last else 0.012, 0.0004) * (t >= b)
        x += n * e * (1.0 if last else 0.85)
    return norm(drive(x, drv))


def psy_snare():
    t = t_axis(0.22)
    tone = sweep(t, 330, 210, 0.010) * env(t, 0.06, 0.0005)
    nz = drive(bp(noise(len(t), rng(3)), 2000, 9000), 2.5) * env(t, 0.13, 0.0004)
    return norm(drive(0.35 * tone + 0.9 * nz, 2.0))


def snare2(secs, tone_hz, tone_dec, lo, hi, nz_dec, mix, seed, drv, tail=0.0, tail_dec=0.6, attack=0.0005, top=None):
    """a snare: a falling tone (the skin) and a band of noise (the wires), driven; tail: a dark noise wash after it (a
    room), for the ambient one; top: a low-pass on the whole"""
    t = t_axis(secs)
    tone = (sweep(t, tone_hz * 1.5, tone_hz, 0.010) + 0.4 * np.sin(2 * np.pi * tone_hz * 1.85 * t)) * env(t, tone_dec, attack)
    nz = drive(bp(noise(len(t), rng(seed)), lo, hi), 2.0) * env(t, nz_dec, attack)
    x = tone * (1.0 - mix) + nz * mix * 1.8
    if tail:
        x = x + tail * lp(bp(noise(len(t), rng(seed + 1)), 600, 5000), 3500) * env(t, tail_dec, 0.02)
    x = drive(x, drv)
    if top:
        x = lp(x, top)
    return norm(x)


def claps():
    return {
        "tech_clap": dense_clap(0.40, 0.18, 1, 1.8),
        "hard_clap": dense_clap(0.40, 0.16, 2, 5.0, (0.0, 0.008, 0.017, 0.027)),
        "psy_snare": psy_snare(),
        # 0.13: four more snares (the owner's): short and tight; thick; distorted; soft with a long room
        "psy_snare2": snare2(0.18, 240, 0.045, 2500, 10000, 0.09, 0.70, 5, 2.0),
        "tech_snare": snare2(0.35, 190, 0.11, 1500, 8000, 0.20, 0.60, 7, 1.8),
        "hard_snare": snare2(0.30, 200, 0.09, 1200, 9000, 0.18, 0.65, 9, 6.0, top=6500),
        "amb_snare": snare2(0.90, 180, 0.12, 1200, 6000, 0.30, 0.55, 11, 1.2, tail=0.5, tail_dec=0.8, attack=0.003),
    }


# ---------------------------------------------------------------- hats
def dense_hat(secs, decay, lo, seed, base=1.0, nz=0.5, drv=3.0):
    """a hat with its noise soft-clipped before the envelope: a lower peak for its body, so it is not turned down"""
    t = t_axis(secs)
    x = metal(t, base) * (1 - nz) + noise(len(t), rng(20 + seed)) * nz
    x = hp(drive(hp(x, lo, 3), drv), lo * 0.8, 2)
    e = env(t, decay, 0.0006) ** 0.8
    return norm(x * e)


def long_ride(secs=1.0):
    t = t_axis(secs)
    x = metal(t, 1.45) * 0.55 + noise(len(t), rng(30)) * 0.45
    x = hp(drive(hp(x, 4200, 3), 2.2), 3800, 2)
    bell = 0.35 * (np.sin(2 * np.pi * 2350 * t) + 0.6 * np.sin(2 * np.pi * 3520 * t))
    return norm((x + bell) * (0.4 * env(t, 0.12, 0.0005) + 0.6 * env(t, secs, 0.003)))


def hats():
    return {
        # (0.10: the body lower, 4.5-5.5 kHz, than a classic hat's 7 kHz: what is over ~9 kHz is softened on the way out,
        # so a hat that lives there sounds quieter than the rest)
        "psy_hat": dense_hat(0.12, 0.05, 5500, 1, 1.05, 0.55, 4.5),
        "tech_hat": dense_hat(0.16, 0.07, 5000, 2, 1.0, 0.5, 4.5),
        "open_hat": dense_hat(0.45, 0.32, 4800, 3, 1.0, 0.55, 4.5),
        "psy_open2": dense_hat(0.26, 0.17, 5200, 4, 1.1, 0.6, 4.5),
        "long_ride": long_ride(),
    }


# ---------------------------------------------------------------- industrial / hard techno percussion
def metal_hit(secs=0.45):
    t = t_axis(secs)
    parts = [(310, 1.0), (493, 0.8), (741, 0.7), (1187, 0.5), (1853, 0.4), (2717, 0.3)]
    x = sum(a * np.sin(2 * np.pi * f * t + i) * env(t, 0.35 / (1 + 0.4 * i), 0.0004) for i, (f, a) in enumerate(parts))
    x = x + 0.6 * bp(noise(len(t), rng(40)), 1500, 8000) * env(t, 0.03, 0.0003)
    return norm(drive(x, 2.5))


def indus_perc(secs=0.25):
    t = t_axis(secs)
    clank = sweep(t, 900, 420, 0.012) * env(t, 0.09, 0.0003)
    rasp = drive(bp(noise(len(t), rng(41)), 800, 4000), 4.0) * env(t, 0.06, 0.0003)
    return norm(drive(clank + 0.8 * rasp, 3.0))


def noise_hit(secs=0.30):
    t = t_axis(secs)
    x = drive(bp(noise(len(t), rng(42)), 300, 6000), 4.0)
    return norm(x * env(t, 0.20, 0.0004) ** 0.7)


def perc():
    return {"metal_hit": metal_hit(), "indus_perc": indus_perc(), "noise_hit": noise_hit()}


# ---------------------------------------------------------------- effects
def zap(secs=0.30):
    """the psytrance laser: a sine that falls fast over three octaves, a touch of FM"""
    t = t_axis(secs)
    f = 90 + 3200 * np.exp(-t / 0.045)
    ph = 2 * np.pi * np.cumsum(f) / SR
    x = np.sin(ph + 1.2 * np.sin(ph * 2.01))
    return norm(drive(x, 1.6) * env(t, 0.26, 0.0008))


def glitch(secs=0.18):
    """a bit-crushed, sample-held blip"""
    t = t_axis(secs)
    x = np.sign(np.sin(2 * np.pi * 620 * t)) * 0.6 + np.sin(2 * np.pi * 1870 * t) * 0.4
    hold = 9
    x = np.repeat(x[::hold], hold)[:len(t)]
    x = np.round(x * 6) / 6
    return norm(x * env(t, 0.14, 0.0004))


def sweep_fx(secs=1.2):
    """a white-noise rise: the band climbs and the level grows, cut at the top"""
    t = t_axis(secs)
    n = noise(len(t), rng(50))
    out = np.zeros(len(t))
    blocks = 24
    L = len(t) // blocks
    for b in range(blocks):
        lo = 400 * (2 ** (b / blocks * 4.0))
        seg = bp(n, lo, min(lo * 2.5, SR / 2 - 300))[b * L:(b + 1) * L]
        out[b * L:(b + 1) * L] = seg
    e = (t / secs) ** 1.5
    e[-int(0.02 * SR):] *= np.linspace(1, 0, int(0.02 * SR))
    return norm(drive(out, 2.0) * e)


def fx():
    return {"zap": zap(), "glitch": glitch(), "sweep": sweep_fx()}


# ---------------------------------------------------------------- bells, stabs (pitched, root middle C)
C4 = 261.626


def space_bell(secs=1.0):
    """a soft, clean bell for the ambient (0.13: the owner found the FM bell too harsh): sines at the note and a few
    partials, the upper ones dying first, a gentle FM touch at a whole ratio (2) so nothing rasps, a soft attack"""
    t = t_axis(secs)
    parts = [(1.0, 1.0, 2.4), (2.0, 0.35, 1.2), (3.0, 0.12, 0.6), (4.07, 0.05, 0.35)]   # (ratio, level, decay s)
    x = np.zeros(len(t))
    for r, a, d in parts:
        x += a * np.sin(2 * np.pi * C4 * r * t + 0.3 * np.exp(-t / 0.15) * np.sin(2 * np.pi * C4 * 2.0 * t)) * env(t, d, 0.004)
    return norm(x)                            # it rings on past its second: a held key keeps it (the EDIT page's loop)


def stab(secs=0.40):
    """a techno minor chord stab: saws (root, minor third, fifth, octave) through a falling low-pass"""
    t = t_axis(secs)
    x = saw_stack(t, [C4, C4 * 1.18921, C4 * 1.49831, C4 * 2.0], 900.0, 5000.0, 0.04, 1.2)
    return norm(drive(x, 1.4) * env(t, 0.32, 0.002))


def keys():
    return {"space_bell": space_bell(), "stab": stab()}


# ---------------------------------------------------------------- basses (root C2, 65 Hz, as make_drumx_kit's)
def basses():
    f = BASS_HZ
    out = {}
    t = t_axis(0.18)
    # ROLL MID: brighter rolling pluck
    y = saw_stack(t, [f - 5, f + 5], 420.0, 4200.0, 0.025, 2.2) * 0.55 + 0.7 * np.sin(2 * np.pi * f * t)
    out["roll_mid"] = norm(drive(y, 1.4)) * env(t, 0.16, 0.002)
    # ROLL DARK: the filter barely opens, more sine
    y = saw_stack(t, [f - 5, f + 5], 200.0, 1500.0, 0.03, 1.6) * 0.45 + 1.0 * np.sin(2 * np.pi * f * t)
    out["roll_dark"] = norm(drive(y, 1.3)) * env(t, 0.16, 0.002)
    # ROLL FM: an FM pluck, the index snaps shut
    idx = 3.0 * np.exp(-t / 0.02)
    y = np.sin(2 * np.pi * f * t + idx * np.sin(2 * np.pi * f * t))
    out["roll_fm"] = norm(drive(y, 1.5)) * env(t, 0.16, 0.002)
    # TECH BASS: a held techno sub bass: mostly the sine, its octave, a little of two saws 5 Hz apart (the loop joins
    # every 0.2 s)
    t2 = t_axis(0.5)
    y = (1.0 * np.sin(2 * np.pi * f * t2) + 0.10 * np.sin(2 * np.pi * 2 * f * t2)
         + 0.05 * saw_stack(t2, [f - 5, f + 5], 320.0, 1200.0, 0.04, 1.0))
    out["tech_bass"] = norm(drive(y, 1.05))
    return out


# ---------------------------------------------------------------- pads (held: loops of whole periods)
PAD_HZ = 130.0          # C3 (130.8 Hz) rounded to whole Hz; the partials are 2 Hz apart, so the sound repeats every 0.5 s


def pads():
    t = t_axis(1.0)
    f = PAD_HZ
    out = {}
    # DRONE: a low drone, sines with a slow beat
    y = sum(a * np.sin(2 * np.pi * h * t + i) for i, (h, a) in enumerate([(f - 2, 1.0), (f, 1.0), (f + 2, 0.8),
                                                                          (2 * f, 0.5), (3 * f + 2, 0.25), (f / 2, 0.8)]))
    out["drone"] = norm(drive(y * 0.4, 1.3) * np.minimum(1.0, t / 0.15))
    # DARK PAD: detuned saws, low-passed
    y = saw_stack(t, [f - 2, f, f + 2], 700.0, 700.0, 1.0, 0.8)
    out["dark_pad"] = norm(y * np.minimum(1.0, t / 0.2))
    # AIR PAD: noise through bands at the chord's notes (a breath), a long cross-faded loop
    n = noise(len(t), rng(60))
    y = sum(bp(n, h * 0.97, h * 1.03, 2) for h in (2 * f, 2.5 * f, 3 * f, 4 * f))
    out["air_pad"] = norm(y * np.minimum(1.0, t / 0.2))
    return out


def kit():
    out = {}
    for part in (kicks, claps, hats, perc, fx, keys, basses, pads):
        out.update(part())
    return out


if __name__ == "__main__":
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    k = kit()
    for name, x in k.items():
        write(f"{out}/{name}.wav", x)
    print(len(k), "sounds in", out)
