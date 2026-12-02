#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Drum X's own synthesized drum and percussion sounds (Maker Hip). Written from scratch for Drum X: no sample, no preset
# and no code of another firmware. The sounds it makes are CC0 1.0.
"""Drum X's synthesized kit: kicks, snares, claps, hats, cymbals, toms and percussion as 22 050 Hz mono WAV files.

    tools/make_drumx_kit.py OUTDIR

The same files come out every time (a fixed noise seed). tools/make_sounds.py then cuts, levels and stores them
(tools/drumx_sounds.json names each one)."""
import sys, wave
import numpy as np
from scipy import signal

SR = 22050
RNG_SEED = 20261130


def t_axis(secs):
    return np.arange(int(secs * SR)) / SR


def env(t, decay, attack=0.0015, power=1.0):
    """exponential decay (decay = time to -60 dB), a short linear attack against a click"""
    e = np.exp(-6.9078 * (t / decay)) ** power
    if attack > 0:
        a = np.minimum(1.0, t / attack)
        e = e * a
    return e


def sweep(t, f0, f1, k):
    """a sine whose pitch falls from f0 to f1 (time constant k seconds); the phase is the integral, so it is clean"""
    f = f1 + (f0 - f1) * np.exp(-t / k)
    return np.sin(2 * np.pi * np.cumsum(f) / SR)


def noise(n, rng):
    return rng.uniform(-1.0, 1.0, n)


def bp(x, lo, hi, order=2):
    hi = min(hi, SR / 2 - 200.0)
    sos = signal.butter(order, [lo, hi], btype="band", fs=SR, output="sos")
    return signal.sosfilt(sos, x)


def hp(x, f, order=2):
    return signal.sosfilt(signal.butter(order, f, btype="high", fs=SR, output="sos"), x)


def lp(x, f, order=2):
    return signal.sosfilt(signal.butter(order, f, btype="low", fs=SR, output="sos"), x)


def drive(x, g):
    return np.tanh(x * g) / np.tanh(g)


def norm(x, peak=0.95):
    m = float(np.max(np.abs(x)))
    return x * (peak / m) if m > 0 else x


# ---------------------------------------------------------------- kicks
def kick(secs, f0, f1, k, decay, click=0.25, drv=1.0, body_lp=None):
    t = t_axis(secs)
    body = sweep(t, f0, f1, k) * env(t, decay, 0.0008)
    c = hp(noise(len(t), np.random.default_rng(RNG_SEED)), 1500) * env(t, 0.012, 0.0002) * click
    x = body + c
    if body_lp:
        x = lp(x, body_lp)
    return norm(drive(x, drv))


def kicks():
    return {
        "psy_kick": kick(0.50, 130, 45, 0.035, 0.40, 0.16, 1.15),          # long punch, the psytrance thump
        "psy_punch": kick(0.38, 170, 50, 0.025, 0.28, 0.25, 1.5),          # shorter, harder
        "dnb_kick": kick(0.28, 110, 55, 0.020, 0.19, 0.14, 1.1),           # tight for the fast bars
        "sub_kick": kick(0.95, 120, 50, 0.060, 0.80, 0.05, 1.1, body_lp=220),   # 808-style, long and deep
        "kick_909": kick(0.40, 150, 48, 0.030, 0.30, 0.18, 1.8),
        "hard_kick": kick(0.34, 160, 52, 0.022, 0.24, 0.35, 3.0),
    }


# ---------------------------------------------------------------- snares, claps
def snare(secs, tone_hz, tone_dec, noise_lo, noise_hi, noise_dec, mix=0.6, seed=1, drv=1.0):
    rng = np.random.default_rng(RNG_SEED + seed)
    t = t_axis(secs)
    tone = (sweep(t, tone_hz * 1.6, tone_hz, 0.008) + 0.5 * np.sin(2 * np.pi * tone_hz * 1.9 * t)) * env(t, tone_dec, 0.0006)
    nz = bp(noise(len(t), rng), noise_lo, noise_hi) * env(t, noise_dec, 0.0005)
    return norm(drive(tone * (1.0 - mix) + nz * mix * 2.2, drv))


def clap(secs, tail, seed, bursts=(0.0, 0.011, 0.022, 0.034)):
    rng = np.random.default_rng(RNG_SEED + seed)
    t = t_axis(secs)
    n = bp(noise(len(t), rng), 900, 4800)
    x = np.zeros(len(t))
    for i, b in enumerate(bursts):
        last = i == len(bursts) - 1
        e = env(np.maximum(0.0, t - b), tail if last else 0.012, 0.0004) * (t >= b)
        x += n * e * (1.0 if last else 0.8)
    return norm(x)


def snares():
    t = t_axis(0.08)
    rng = np.random.default_rng(RNG_SEED + 9)
    rim = (np.sin(2 * np.pi * 1700 * t) * 0.6 + np.sin(2 * np.pi * 480 * t)) * env(t, 0.03, 0.0003)
    rim = rim + hp(noise(len(t), rng), 2500) * env(t, 0.01, 0.0002) * 0.5
    return {
        "dnb_snare": snare(0.32, 185, 0.11, 1800, 8500, 0.20, 0.62, 1, 1.4),
        "dnb_crack": snare(0.26, 245, 0.07, 2400, 9500, 0.14, 0.72, 2, 1.8),
        "snare_909": snare(0.34, 200, 0.10, 1500, 7500, 0.22, 0.58, 3, 1.2),
        "ghost_snare": snare(0.11, 210, 0.04, 1800, 7000, 0.06, 0.65, 4, 1.0) * 0.6,
        "rimshot": norm(rim),
        "clap_909": clap(0.40, 0.14, 5),
        "clap_long": clap(0.50, 0.26, 6, (0.0, 0.010, 0.020, 0.031, 0.046)),
    }


# ---------------------------------------------------------------- hats and cymbals
METAL = [205.3, 304.4, 369.6, 522.7, 540.0, 800.0]   # the usual non-harmonic square-wave stack (ratios of a classic hat)


def metal(t, base=1.0):
    x = np.zeros(len(t))
    for f in METAL:
        x += signal.square(2 * np.pi * f * base * t * 2.2)
    return x / len(METAL)


def hat(secs, decay, lo=6000, seed=0, base=1.0, nz=0.5):
    rng = np.random.default_rng(RNG_SEED + 20 + seed)
    t = t_axis(secs)
    x = metal(t, base) * (1 - nz) + noise(len(t), rng) * nz
    x = hp(x, lo, 3)
    return norm(x * env(t, decay, 0.0004))


def cymbal(secs, decay, lo, seed, nz=0.75):
    rng = np.random.default_rng(RNG_SEED + 40 + seed)
    t = t_axis(secs)
    x = metal(t, 1.3) * (1 - nz) + noise(len(t), rng) * nz
    x = hp(x, lo, 3)
    return norm(x * (0.35 * env(t, decay * 0.25, 0.0005) + 0.65 * env(t, decay, 0.002)))


def hats():
    return {
        "hat_909": hat(0.16, 0.045, 7000, 1),
        "hat_tight": hat(0.09, 0.022, 7500, 2, 1.1),
        "open_909": hat(0.55, 0.30, 6500, 3),
        "pedal_hat": hat(0.12, 0.035, 5500, 4, 0.9),
        "sizzle_hat": hat(0.70, 0.45, 8000, 5, 1.2, 0.7),
        "psy_open": hat(0.30, 0.13, 7000, 6, 1.0, 0.6),
        "ride_909": cymbal(0.90, 0.65, 4500, 1, 0.45),
        "crash_909": cymbal(1.00, 0.80, 3500, 2),
        "splash": cymbal(0.55, 0.38, 5000, 3),
        "china": cymbal(0.85, 0.60, 2800, 4, 0.6),
    }


# ---------------------------------------------------------------- toms
def tom(f, dec, secs=0.55):
    t = t_axis(secs)
    x = sweep(t, f * 1.7, f, 0.025) * env(t, dec, 0.0008) + 0.25 * hp(noise(len(t), np.random.default_rng(RNG_SEED + 60)), 2000) * env(t, 0.01)
    return norm(drive(x, 1.4))


def toms():
    return {"tom_low": tom(95, 0.40, 0.6), "tom_mid": tom(145, 0.32), "tom_high": tom(215, 0.26, 0.45)}


# ---------------------------------------------------------------- percussion
def membrane(f, dec, secs, slap=0.3, seed=0, harm=(1.0, 1.58, 2.14)):
    """a hand drum: a few inharmonic partials with a short pitch drop and a noise slap"""
    t = t_axis(secs)
    x = np.zeros(len(t))
    for i, h in enumerate(harm):
        x += (0.6 ** i) * sweep(t, f * h * 1.12, f * h, 0.012) * env(t, dec / (1 + 0.7 * i), 0.0005)
    s = bp(noise(len(t), np.random.default_rng(RNG_SEED + 70 + seed)), 700, 5000) * env(t, 0.015, 0.0003) * slap
    return norm(x + s)


def ping(freqs, dec, secs, amps=None, seed=0, nz=0.0):
    t = t_axis(secs)
    x = np.zeros(len(t))
    for i, f in enumerate(freqs):
        a = 1.0 if amps is None else amps[i]
        x += a * np.sin(2 * np.pi * f * t) * env(t, dec / (1 + 0.5 * i), 0.0004)
    if nz:
        x += nz * hp(noise(len(t), np.random.default_rng(RNG_SEED + 80 + seed)), 3000) * env(t, 0.008, 0.0002)
    return norm(x)


def shaker(secs, attack, decay, lo, hi, seed):
    rng = np.random.default_rng(RNG_SEED + 90 + seed)
    t = t_axis(secs)
    e = np.minimum(1.0, t / attack) * np.exp(-6.9078 * np.maximum(0.0, t - attack) / decay)
    return norm(bp(noise(len(t), rng), lo, hi) * e)


def guiro(secs=0.32):
    rng = np.random.default_rng(RNG_SEED + 99)
    t = t_axis(secs)
    teeth = (np.sin(2 * np.pi * 52 * t * (1.0 + 0.4 * t / secs)) > 0.2).astype(float)       # the scraper's ridges
    x = bp(noise(len(t), rng), 1800, 7000) * teeth * np.minimum(1.0, t / 0.01) * np.exp(-3.0 * t / secs)
    return norm(x)


def snap(secs=0.12):
    rng = np.random.default_rng(RNG_SEED + 101)
    t = t_axis(secs)
    x = bp(noise(len(t), rng), 1500, 5200) * env(t, 0.03, 0.0003) + 0.5 * np.sin(2 * np.pi * 1200 * t) * env(t, 0.02, 0.0003)
    return norm(x)


def percussion():
    return {
        "conga_hi": membrane(330, 0.22, 0.35, 0.35, 1),
        "conga_lo": membrane(215, 0.30, 0.45, 0.30, 2),
        "bongo_hi": membrane(470, 0.15, 0.25, 0.40, 3),
        "bongo_lo": membrane(330, 0.19, 0.28, 0.35, 4),
        "timbale": norm(membrane(520, 0.16, 0.30, 0.6, 5, (1.0, 1.35, 2.2)) + 0.4 * hp(shaker(0.30, 0.0008, 0.08, 3000, 9000, 6), 2500)),
        "claves": ping([2500, 2650], 0.06, 0.15, [1.0, 0.5], 1),
        "block_hi": ping([1650, 2470], 0.05, 0.14, [1.0, 0.35], 2, 0.15),
        "block_lo": ping([1050, 1600], 0.06, 0.16, [1.0, 0.35], 3, 0.15),
        "triangle": ping([2180, 4570, 7100], 0.60, 0.8, [1.0, 0.5, 0.25], 4),
        "shaker": shaker(0.20, 0.018, 0.07, 5500, 10000, 1),
        "cabasa": shaker(0.14, 0.004, 0.05, 4000, 10000, 2),
        "tambourine": norm(shaker(0.34, 0.002, 0.16, 5000, 10200, 3) + 0.5 * ping([3250, 5400], 0.10, 0.34, [1.0, 0.6], 5)),
        "maracas": shaker(0.16, 0.010, 0.06, 4500, 10000, 4),
        "agogo": ping([740, 1180, 1710], 0.35, 0.5, [1.0, 0.55, 0.3], 6),
        "guiro": guiro(),
        "finger_snap": snap(),
        "chime": ping([1318, 2637, 3951, 5272], 0.80, 1.0, [1.0, 0.6, 0.35, 0.2], 7),
        "water_drop": norm(sweep(t_axis(0.35), 700, 1900, 0.05) * env(t_axis(0.35), 0.18, 0.001) * np.minimum(1.0, t_axis(0.35) / 0.004)),
        "bamboo": ping([980, 1470, 2290], 0.18, 0.3, [1.0, 0.7, 0.4], 8, 0.2),
    }


# ---- synthesized basses (Drum X round 4). Root C2, tuned to 65 Hz: every oscillator is a whole number of Hz apart (5 Hz
# steps), so the steady part repeats exactly every 0.2 s and its loop joins without a click. The tone is built from
# harmonics (a saw: 1/k) shaped by a two-pole low-pass whose cutoff falls from an opening to its rest in the first
# ~0.1 s; the cutoff reaches its rest before the loop starts.
BASS_HZ = 65.0


def lp2(f, fc, q=0.707):
    """gain of a two-pole low-pass at f (arrays), cutoff fc, resonance q"""
    r = f / fc
    return 1.0 / np.sqrt((1.0 - r * r) ** 2 + (r / q) ** 2)


def saw_stack(t, freqs, fc_rest, fc_open, tau, q=0.707, gains=None):
    """detuned saws through a falling low-pass: additive, so the filter may move while the pitch stays exact"""
    fc = fc_rest + (fc_open - fc_rest) * np.exp(-t / tau)
    y = np.zeros_like(t)
    for n, f0 in enumerate(freqs):
        g = 1.0 if gains is None else gains[n]
        for k in range(1, int(SR * 0.45 / f0)):
            y += g * np.sin(2 * np.pi * k * f0 * t + 0.7 * n) / k * lp2(k * f0, fc, q)
    return y


def norm(x, peak=0.95):
    return x / max(1e-9, np.max(np.abs(x))) * peak


def basses():
    f = BASS_HZ
    t = t_axis(0.5)
    out = {}
    # FAT SAW: five saws 5 Hz apart (a thick chorus), the fundamental on top, a bright opening that settles
    y = saw_stack(t, [f - 10, f - 5, f, f + 5, f + 10], 650.0, 3200.0, 0.025, 0.9) * 0.2
    out["fat_saw"] = norm(y + 0.9 * np.sin(2 * np.pi * f * t))
    # REESE (drum and bass): three saws, the outer two 5 Hz either way; the beat is the growl
    y = saw_stack(t, [f - 5, f, f + 5], 420.0, 1800.0, 0.03, 1.4) * 0.3
    out["reese"] = norm(y + 0.6 * np.sin(2 * np.pi * f * t))
    # SQR FAT: squares (odd harmonics) and a saw, heavy and hollow
    y = np.zeros_like(t)
    for n, f0 in enumerate([f - 5, f, f + 5]):
        for k in range(1, int(SR * 0.45 / f0), 2):
            y += np.sin(2 * np.pi * k * f0 * t + 0.5 * n) / k * lp2(k * f0, 520.0 + 1500.0 * np.exp(-t / 0.03), 1.0)
    out["sqr_fat"] = norm(y + 1.0 * np.sin(2 * np.pi * f * t))
    # PSY ROLL: the short plucked bass of a rolling psytrance line: a saw, the filter shut quickly, gone in 0.17 s
    t2 = t_axis(0.2)
    y = saw_stack(t2, [f - 5, f + 5], 260.0, 3600.0, 0.03, 2.0) * 0.5 + 0.8 * np.sin(2 * np.pi * f * t2)
    out["psy_roll"] = norm(y) * env(t2, 0.17, 0.002)
    # 808 SUB: a sine that falls a fifth in 30 ms onto the note, a long decay, a little warmth from soft clipping
    t3 = t_axis(0.5)
    ph = np.cumsum(f * (1.0 + 1.0 * np.exp(-t3 / 0.012))) / SR
    y = np.tanh(2.2 * np.sin(2 * np.pi * ph)) * env(t3, 0.45, 0.002)
    out["sub_808"] = norm(y)
    # ACID 303: a saw through a resonant low-pass that snaps shut
    t4 = t_axis(0.28)
    y = saw_stack(t4, [f], 180.0, 3000.0, 0.07, 6.0)
    out["acid_303"] = norm(y) * env(t4, 0.27, 0.002)
    return out


def kit():
    out = {}
    for part in (kicks, snares, hats, toms, percussion, basses):
        out.update(part())
    return out


def write(path, x):
    xi = np.clip(np.round(x * 32767.0), -32768, 32767).astype("<i2")
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes(xi.tobytes())


if __name__ == "__main__":
    import os
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    k = kit()
    for name, x in k.items():
        write(f"{out}/{name}.wav", x)
    print(len(k), "sounds in", out)
