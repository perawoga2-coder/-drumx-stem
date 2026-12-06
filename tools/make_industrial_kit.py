#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Drumx stem's industrial kit (Maker Hip): synthesized industrial-techno / hard-techno / psytrance percussion with
# LFOs inside the sound (pitch, filter, FM index, level, ring-mod). Written from scratch: no sample, no preset and no
# code of another firmware. The sounds it makes are CC0 1.0.
"""Drumx stem's industrial kit: 22 050 Hz mono WAV files, 15 one-shots.

    tools/make_industrial_kit.py OUTDIR

The same files come out every time (fixed noise seed). tools/make_sounds.py then cuts, levels and stores them
(tools/stem_sounds.json names each one, source "ind")."""
import sys, os, wave
import numpy as np
from scipy import signal

SR = 22050
rng = np.random.default_rng(7)


def t_(d):
    return np.arange(int(SR * d)) / SR


def env(t, a, decay):
    e = np.exp(-t / decay)
    if a > 0:
        e *= np.minimum(1.0, t / a)
    return e


def lfo(t, rate, shape='sine', phase=0.0):
    p = 2 * np.pi * rate * t + phase
    if shape == 'sine':
        return np.sin(p)
    if shape == 'tri':
        return 2 / np.pi * np.arcsin(np.sin(p))
    if shape == 'saw':
        return 2 * ((rate * t + phase / (2 * np.pi)) % 1.0) - 1
    if shape == 'sq':
        return np.sign(np.sin(p))
    raise ValueError(shape)


def osc_from_freq(f):
    return np.sin(2 * np.pi * np.cumsum(f) / SR)


def lp_sweep(x, cutoff):
    """one-pole low-pass whose cutoff (Hz) changes every sample"""
    a = 1 - np.exp(-2 * np.pi * np.clip(cutoff, 20, 10000) / SR)
    y = np.empty_like(x)
    s = 0.0
    for i in range(len(x)):
        s += a[i] * (x[i] - s)
        y[i] = s
    return y


def hp(x, f):
    b, a = signal.butter(2, f / (SR / 2), 'high')
    return signal.lfilter(b, a, x)


def bp(x, lo, hi):
    b, a = signal.butter(2, [lo / (SR / 2), hi / (SR / 2)], 'band')
    return signal.lfilter(b, a, x)


def drive(x, g):
    return np.tanh(g * x) / np.tanh(g)


def norm(x, peak=0.89):
    return x / (np.max(np.abs(x)) + 1e-9) * peak


def fade_end(x, ms=8):
    n = int(SR * ms / 1000)
    x = x.copy()
    x[-n:] *= np.linspace(1, 0, n)
    return x


# 1. WOBBLE KICK: pitch falls, a 6 Hz triangle LFO bends the pitch, a 9 Hz sine LFO breathes the level
def wobble_kick():
    t = t_(0.9)
    f = 42 + 150 * np.exp(-t / 0.035)
    f = f * (1 + 0.22 * lfo(t, 6, 'tri') * np.minimum(1, t / 0.15))
    x = osc_from_freq(f) * env(t, 0.001, 0.32)
    x *= 1 + 0.35 * lfo(t, 9, 'sine') * np.minimum(1, t / 0.2)
    x += 0.35 * np.sin(2 * np.pi * 55 * t) * env(t, 0, 0.5)
    return fade_end(norm(drive(x, 4.0)))


# 2. FM SNARE: FM index is pushed by a 38 Hz saw LFO; the noise band is swept by a 11 Hz LFO
def fm_snare():
    t = t_(0.38)
    idx = 3.0 + 3.0 * lfo(t, 38, 'saw')
    mod = np.sin(2 * np.pi * 190 * 1.41 * t)
    body = np.sin(2 * np.pi * 190 * t + idx * mod * env(t, 0, 0.07)) * env(t, 0, 0.09)
    n = rng.standard_normal(len(t))
    fc = 2200 + 1600 * lfo(t, 11, 'sine')
    noise = lp_sweep(hp(n, 900), fc * 2) * env(t, 0.0005, 0.07)
    return fade_end(norm(drive(0.7 * body + 1.1 * noise, 2.5)))


# 3. METAL RING: inharmonic partials; a 23 Hz LFO ring-modulates, a 5 Hz LFO sweeps the filter
def metal_ring():
    t = t_(0.7)
    base = 310
    x = np.zeros_like(t)
    for r, a in ((1, 1), (1.47, 0.8), (1.98, 0.7), (2.53, 0.5), (3.13, 0.4), (4.07, 0.25)):
        x += a * np.sign(np.sin(2 * np.pi * base * r * t)) * 0.4 + a * np.sin(2 * np.pi * base * r * t)
    x *= 0.5 + 0.5 * lfo(t, 23, 'sine')                    # ring-mod style tremolo at audio-ish speed
    x = lp_sweep(x, 2500 + 1800 * lfo(t, 5, 'tri'))
    x *= env(t, 0.0008, 0.22)
    return fade_end(norm(drive(x, 2.0)))


# 4. FLUTTER HAT: bright noise; a 31 Hz saw LFO moves the high-pass so the hat shimmers and chops
def flutter_hat():
    t = t_(0.16)
    n = rng.standard_normal(len(t))
    y = np.empty_like(n)
    sig = hp(n, 5500)
    gate = 0.55 + 0.45 * lfo(t, 31, 'saw')
    y = sig * gate * env(t, 0.0003, 0.045)
    return fade_end(norm(y), 4)


# 5. GRIND TOM: low saw with a 5 Hz pitch LFO, then bit-reduced and sample-rate-reduced
def grind_tom():
    t = t_(0.55)
    f = 80 + 70 * np.exp(-t / 0.08)
    f = f * (1 + 0.12 * lfo(t, 5, 'sine'))
    ph = np.cumsum(f) / SR
    x = 2 * (ph % 1.0) - 1
    x = lp_sweep(x, 700 + 600 * lfo(t, 7, 'tri'))
    x *= env(t, 0.001, 0.2)
    hold = 5
    x = np.repeat(x[::hold], hold)[:len(t)]                # sample-rate reduction
    x = np.round(x * 6) / 6                                # bit reduction
    return fade_end(norm(drive(x, 3.0)))


# 6. RAZOR CLAP: noise bursts chopped by a 70 Hz square LFO (a machine-gun), band swept by a slow LFO
def razor_clap():
    t = t_(0.32)
    n = rng.standard_normal(len(t))
    sw = 1400 + 700 * lfo(t, 4, 'sine')
    x = lp_sweep(hp(n, 700), sw * 2)
    gate = 0.5 + 0.5 * lfo(t, 70, 'sq')
    gate = np.where(t < 0.05, gate, 1 - 0.7 * (1 - gate))   # the first 50 ms is fully chopped, then it rings
    x *= gate * env(t, 0.0004, 0.085)
    return fade_end(norm(drive(x, 2.2)))


def svf_lp(x, cutoff, q):
    """state-variable low-pass, cutoff (Hz) per sample, q = 1/Q"""
    f = 2 * np.sin(np.pi * np.clip(cutoff, 30, 5000) / SR)
    low = band = 0.0
    y = np.empty_like(x)
    for i in range(len(x)):
        low += f[i] * band
        high = x[i] - low - q * band
        band += f[i] * high
        y[i] = low
    return y


# 1. KICK HARD: heavy and distorted; a 3 Hz LFO pumps the tail like a compressor breathing
def kick_hard():
    t = t_(0.8)
    f = 38 + 230 * np.exp(-t / 0.028)
    x = osc_from_freq(f) * env(t, 0.0005, 0.36)
    x *= 1 + 0.5 * lfo(t, 3, 'sine') * np.minimum(1, t / 0.25)
    click = hp(rng.standard_normal(len(t)), 3000) * env(t, 0, 0.004) * 0.35
    return fade_end(norm(drive(x * 2.2 + click, 6.0)))


# 2. KICK PSY: tight, clicky, short; the pitch has a fast 17 Hz LFO flutter that gives the "rubber" bounce
def kick_psy():
    t = t_(0.3)
    f = 52 + 170 * np.exp(-t / 0.018)
    f = f * (1 + 0.08 * lfo(t, 17, 'sine') * np.exp(-t / 0.08))
    x = osc_from_freq(f) * env(t, 0.0003, 0.1)
    click = hp(rng.standard_normal(len(t)), 4000) * env(t, 0, 0.002) * 0.4
    return fade_end(norm(drive(x * 1.6 + click, 3.0)), 6)


# 3. RUMBLE TAIL: the long dark tail of a techno kick: sub plus low noise, a 2.5 Hz LFO moves level and cutoff
def rumble_tail():
    t = t_(1.0)
    sub = np.sin(2 * np.pi * 44 * t + 1.5 * lfo(t, 2.5, 'sine'))
    n = rng.standard_normal(len(t))
    r = lp_sweep(n, 220 + 160 * lfo(t, 2.5, 'tri', 1.0))
    x = (sub * 0.8 + r * 3.0) * env(t, 0.004, 0.45)
    x *= 0.65 + 0.35 * lfo(t, 2.5, 'sine')
    return fade_end(norm(drive(x, 3.0)), 20)


# 4. SNARE CRUSH: tone plus noise, bit-crushed; a 9 Hz LFO sweeps how hard the sample rate is cut
def snare_crush():
    t = t_(0.3)
    body = np.sin(2 * np.pi * (210 + 120 * np.exp(-t / 0.02)) * t) * env(t, 0, 0.06)
    n = hp(rng.standard_normal(len(t)), 1200) * env(t, 0.0003, 0.07)
    x = 0.6 * body + 1.0 * n
    hold = (2 + 6 * (0.5 + 0.5 * lfo(t, 9, 'sine'))).astype(int)
    y = np.empty_like(x)
    cur = 0.0
    cnt = 0
    for i in range(len(x)):
        if cnt <= 0:
            cur = x[i]
            cnt = hold[i]
        cnt -= 1
        y[i] = cur
    y = np.round(y * 9) / 9
    return fade_end(norm(drive(y, 2.5)), 6)


# 5. OPEN HAT SWIRL: an open hat through a comb filter whose delay is swept by a 6 Hz LFO (a phaser-like swirl)
def hat_open_swirl():
    t = t_(0.42)
    n = hp(rng.standard_normal(len(t)), 5000) * env(t, 0.0004, 0.12)
    d = (SR * (0.0012 + 0.0008 * lfo(t, 6, 'sine'))).astype(int)
    y = n.copy()
    for i in range(len(n)):
        j = i - d[i]
        if j >= 0:
            y[i] = n[i] + 0.85 * n[j]
    return fade_end(norm(y), 10)


# 6. RIDE GLASS: glassy inharmonic ring; a 4.5 Hz LFO shimmers the level and a 13 Hz LFO bends the pitch a little
def ride_glass():
    t = t_(0.8)
    x = np.zeros_like(t)
    for r, a in ((1, 1), (2.76, 0.8), (5.4, 0.6), (8.93, 0.45), (11.34, 0.3)):
        f = 520 * r * (1 + 0.004 * lfo(t, 13, 'sine'))
        x += a * np.sin(2 * np.pi * np.cumsum(f) / SR)
    x *= 0.6 + 0.4 * lfo(t, 4.5, 'sine') * np.exp(-t / 0.5)
    x *= env(t, 0.0005, 0.3)
    x = hp(x, 800)
    return fade_end(norm(x), 12)


# 7. PERC CLANK: a short metal knock; the FM depth is moved by a 60 Hz LFO
def perc_clank():
    t = t_(0.16)
    idx = 4 + 4 * lfo(t, 60, 'tri')
    x = np.sin(2 * np.pi * 540 * t + idx * np.sin(2 * np.pi * 540 * 1.52 * t)) * env(t, 0.0002, 0.03)
    x += 0.4 * hp(rng.standard_normal(len(t)), 3000) * env(t, 0, 0.01)
    return fade_end(norm(drive(x, 2.0)), 5)


# 8. ZAP FM: the psytrance laser: a fast fall from 4 kHz, the FM depth swung by a 50 Hz LFO
def zap_fm():
    t = t_(0.3)
    f = 160 + 3800 * np.exp(-t / 0.045)
    idx = 5 + 4 * lfo(t, 50, 'sine')
    ph = 2 * np.pi * np.cumsum(f) / SR
    x = np.sin(ph + idx * np.sin(ph * 0.5)) * env(t, 0.0003, 0.11)
    return fade_end(norm(drive(x, 1.8)), 8)


# 9. SQUELCH HIT: a resonant acid-style pluck on a low saw; a 9 Hz LFO and a fast decay move the filter
def squelch_hit():
    t = t_(0.34)
    ph = np.cumsum(np.full(len(t), 55.0)) / SR
    saw = 2 * (ph % 1.0) - 1
    cutoff = 350 + 2600 * np.exp(-t / 0.07) + 700 * lfo(t, 9, 'sine') * np.exp(-t / 0.2)
    y = svf_lp(saw, cutoff, 0.16) * env(t, 0.0005, 0.16)
    return fade_end(norm(drive(y * 1.8, 2.5)), 8)


# 10. SWEEP RISER: for psy ambient and techno build-ups; a noise band rises, a 7 Hz LFO wobbles it, the level grows
def sweep_riser():
    t = t_(1.6)
    n = rng.standard_normal(len(t))
    fc = 220 * (2.0 ** (5 * t / 1.6)) * (1 + 0.25 * lfo(t, 7, 'sine'))
    y = svf_lp(n, fc, 0.3)
    y *= (t / 1.6) ** 1.4
    y *= 0.7 + 0.3 * lfo(t, 7, 'sine', 1.0)
    return fade_end(norm(y), 25)



KIT = [
    ('kick_wobble', wobble_kick), ('snare_fm', fm_snare), ('metal_ring', metal_ring),
    ('hat_flutter', flutter_hat), ('tom_grind', grind_tom), ('clap_razor', razor_clap),
    ('kick_slam', kick_hard), ('psy_thump', kick_psy), ('rumble_tail', rumble_tail),
    ('snare_crush', snare_crush), ('hat_swirl', hat_open_swirl), ('ride_glass', ride_glass),
    ('perc_clank', perc_clank), ('zap_fm', zap_fm), ('squelch_hit', squelch_hit),
]


def write_wav(path, x):
    x = np.clip(x, -1, 1)
    with wave.open(path, 'wb') as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        w.writeframes((x * 32767).astype('<i2').tobytes())


if __name__ == '__main__':
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    for name, fn in KIT:
        x = fn()
        write_wav(os.path.join(out, name + '.wav'), x)
    print(len(KIT), 'sounds in', out)
