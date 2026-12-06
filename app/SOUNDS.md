# Drumx stem: the built-in sounds

Made by `tools/compose_sounds.py`. Sounds of Drum X 0.08-beta that fit psytrance, hard psychedelic ambient,
techno and hard techno are kept bit for bit; Drumx stem's own kit is made by `tools/make_stem_kit.py` and its industrial kit (the last 15 sounds) by
`tools/make_industrial_kit.py` (CC0 1.0, from scratch) and stored by `tools/make_sounds.py` from `tools/stem_sounds.json`. Every sound is audio only: no
preset data and no code of another firmware. From Felucca only rendered audio is used, with credit: Felucca by
Leo Kuroshita (Hügelton Instruments).

75 sounds, 358.6 KiB (and 4404 B of decoder states): DRUMS 52, BASS 14, KEYS 2, PAD 3, FX 4.
Stored as IMA ADPCM (4 bits a sample) or, the single cycles, 16-bit PCM; mono. Every sound is brought to the same
loudness (ITU-R BS.1770 K-weighting, the loudest 100 ms at -15.5 dB) with its own peak at -1.0 dBFS at most.

| # | Category | Name | Source | Licence | File | Rate | Length |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | DRUMS | PSY KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_kick.wav` | 22050 Hz | 0.50 s |
| 2 | DRUMS | PSY KICK 2 | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `psy_kick2.wav` | 22050 Hz | 0.30 s |
| 3 | DRUMS | PSY PUNCH | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_punch.wav` | 22050 Hz | 0.38 s |
| 4 | DRUMS | DARK KICK | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `dark_kick.wav` | 22050 Hz | 0.35 s |
| 5 | DRUMS | KICK 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `kick_909.wav` | 22050 Hz | 0.40 s |
| 6 | DRUMS | TECH KICK | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `tech_kick.wav` | 22050 Hz | 0.45 s |
| 7 | DRUMS | RUMBLE KICK | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `rumble_kick.wav` | 22050 Hz | 0.90 s |
| 8 | DRUMS | HARD KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `hard_kick.wav` | 22050 Hz | 0.34 s |
| 9 | DRUMS | DIST KICK | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `dist_kick.wav` | 22050 Hz | 0.40 s |
| 10 | DRUMS | SUB KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sub_kick.wav` | 22050 Hz | 0.95 s |
| 11 | DRUMS | PSY SNARE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `psy_snare.wav` | 22050 Hz | 0.22 s |
| 12 | DRUMS | PSY SNARE 2 | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `psy_snare2.wav` | 22050 Hz | 0.18 s |
| 13 | DRUMS | SNARE 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `snare_909.wav` | 22050 Hz | 0.34 s |
| 14 | DRUMS | TECH SNARE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `tech_snare.wav` | 22050 Hz | 0.35 s |
| 15 | DRUMS | HARD SNARE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `hard_snare.wav` | 22050 Hz | 0.30 s |
| 16 | DRUMS | AMB SNARE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `amb_snare.wav` | 22050 Hz | 0.90 s |
| 17 | DRUMS | TECH CLAP | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `tech_clap.wav` | 22050 Hz | 0.40 s |
| 18 | DRUMS | CLAP 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `clap_909.wav` | 22050 Hz | 0.40 s |
| 19 | DRUMS | CLAP LONG | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `clap_long.wav` | 22050 Hz | 0.50 s |
| 20 | DRUMS | HARD CLAP | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `hard_clap.wav` | 22050 Hz | 0.40 s |
| 21 | DRUMS | PSY HAT | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `psy_hat.wav` | 22050 Hz | 0.12 s |
| 22 | DRUMS | TECH HAT | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `tech_hat.wav` | 22050 Hz | 0.16 s |
| 23 | DRUMS | PSY OPEN 2 | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `psy_open2.wav` | 22050 Hz | 0.26 s |
| 24 | DRUMS | OPEN HAT | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `open_hat.wav` | 22050 Hz | 0.45 s |
| 25 | DRUMS | RIDE 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `ride_909.wav` | 22050 Hz | 0.90 s |
| 26 | DRUMS | LONG RIDE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `long_ride.wav` | 22050 Hz | 1.00 s |
| 27 | DRUMS | CRASH 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `crash_909.wav` | 22050 Hz | 1.00 s |
| 28 | DRUMS | TOM LOW | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_low.wav` | 22050 Hz | 0.60 s |
| 29 | DRUMS | TOM MID | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_mid.wav` | 22050 Hz | 0.55 s |
| 30 | DRUMS | TOM HIGH | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_high.wav` | 22050 Hz | 0.45 s |
| 31 | DRUMS | METAL HIT | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `metal_hit.wav` | 22050 Hz | 0.45 s |
| 32 | DRUMS | INDUS PERC | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `indus_perc.wav` | 22050 Hz | 0.25 s |
| 33 | DRUMS | NOISE HIT | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `noise_hit.wav` | 22050 Hz | 0.30 s |
| 34 | DRUMS | CLAVES | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `claves.wav` | 22050 Hz | 0.15 s |
| 35 | DRUMS | BLOCK HI | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `block_hi.wav` | 22050 Hz | 0.14 s |
| 36 | DRUMS | SHAKER | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `shaker.wav` | 22050 Hz | 0.20 s |
| 37 | DRUMS | WATER DROP | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `water_drop.wav` | 22050 Hz | 0.35 s |
| 38 | DRUMS | CHIME | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `chime.wav` | 22050 Hz | 0.55 s |
| 39 | BASS | PSY ROLL | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_roll.wav` | 22050 Hz | 0.20 s |
| 40 | BASS | ROLL MID | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `roll_mid.wav` | 22050 Hz | 0.18 s |
| 41 | BASS | ROLL DARK | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `roll_dark.wav` | 22050 Hz | 0.18 s |
| 42 | BASS | ROLL FM | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `roll_fm.wav` | 22050 Hz | 0.18 s |
| 43 | BASS | ACID | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Acid C4.flac` | 22050 Hz | 0.44 s |
| 44 | BASS | ACID 303 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `acid_303.wav` | 22050 Hz | 0.28 s |
| 45 | BASS | SQR BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Sqr Bass C3.flac` | 22050 Hz | 0.34 s |
| 46 | BASS | SQR FAT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sqr_fat.wav` | 22050 Hz | 0.34 s |
| 47 | BASS | FAT SAW | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `fat_saw.wav` | 22050 Hz | 0.34 s |
| 48 | BASS | REESE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `reese.wav` | 22050 Hz | 0.34 s |
| 49 | BASS | GROWL BASS | Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds) | Maker Hip's own | `FM Growl Bass C2.wav` | 22050 Hz | 0.50 s |
| 50 | BASS | FM BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Fm Bass C3.flac` | 22050 Hz | 0.34 s |
| 51 | BASS | SUB 808 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sub_808.wav` | 22050 Hz | 0.50 s |
| 52 | BASS | TECH BASS | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `tech_bass.wav` | 22050 Hz | 0.34 s |
| 53 | KEYS | SPACE BELL | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `space_bell.wav` | 22050 Hz | 1.00 s |
| 54 | KEYS | STAB | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `stab.wav` | 22050 Hz | 0.40 s |
| 55 | PAD | DRONE | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `drone.wav` | 22050 Hz | 0.94 s |
| 56 | PAD | DARK PAD | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `dark_pad.wav` | 22050 Hz | 0.95 s |
| 57 | PAD | AIR PAD | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `air_pad.wav` | 22050 Hz | 0.90 s |
| 58 | FX | ZAP | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `zap.wav` | 22050 Hz | 0.30 s |
| 59 | FX | GLITCH | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `glitch.wav` | 22050 Hz | 0.18 s |
| 60 | FX | SWEEP | Drumx stem's own synthesized kit (tools/make_stem_kit.py) | CC0 1.0 | `sweep.wav` | 22050 Hz | 1.16 s |
| 61 | DRUMS | KICK WOBBLE | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `kick_wobble.wav` | 22050 Hz | 0.70 s |
| 62 | DRUMS | KICK SLAM | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `kick_slam.wav` | 22050 Hz | 0.55 s |
| 63 | DRUMS | PSY THUMP | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `psy_thump.wav` | 22050 Hz | 0.30 s |
| 64 | DRUMS | RUMBLE TAIL | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `rumble_tail.wav` | 22050 Hz | 0.70 s |
| 65 | DRUMS | SNARE FM | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `snare_fm.wav` | 22050 Hz | 0.38 s |
| 66 | DRUMS | SNARE CRUSH | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `snare_crush.wav` | 22050 Hz | 0.30 s |
| 67 | DRUMS | CLAP RAZOR | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `clap_razor.wav` | 22050 Hz | 0.32 s |
| 68 | DRUMS | HAT FLUTTER | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `hat_flutter.wav` | 22050 Hz | 0.16 s |
| 69 | DRUMS | HAT SWIRL | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `hat_swirl.wav` | 22050 Hz | 0.42 s |
| 70 | DRUMS | RIDE GLASS | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `ride_glass.wav` | 22050 Hz | 0.55 s |
| 71 | DRUMS | TOM GRIND | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `tom_grind.wav` | 22050 Hz | 0.45 s |
| 72 | DRUMS | METAL RING | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `metal_ring.wav` | 22050 Hz | 0.50 s |
| 73 | DRUMS | PERC CLANK | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `perc_clank.wav` | 22050 Hz | 0.16 s |
| 74 | DRUMS | SQUELCH HIT | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `squelch_hit.wav` | 22050 Hz | 0.34 s |
| 75 | FX | ZAP FM | Drumx stem's industrial kit (tools/make_industrial_kit.py) | CC0 1.0 | `zap_fm.wav` | 22050 Hz | 0.30 s |

Sources:

- **bank**: Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank). rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments). Audio only: no preset data and no code.
- **fm**: Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds). Maker Hip's own. Made by Maker Hip's tools/make_fm_bank.py from Maker Hip's own patches.
- **ind**: Drumx stem's industrial kit (tools/make_industrial_kit.py). CC0 1.0. Made from scratch by Maker Hip's script: no sample, preset or code of another firmware.
- **stem**: Drumx stem's own synthesized kit (tools/make_stem_kit.py). CC0 1.0. Made from scratch by Maker Hip's script: no sample, preset or code of another firmware.
- **synth**: Drum X's own synthesized kit (tools/make_drumx_kit.py). CC0 1.0. Made from scratch by Maker Hip's script: no sample, preset or code of another firmware.
