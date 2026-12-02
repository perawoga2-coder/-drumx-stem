# Drum X: the built-in sounds

Made by `tools/compose_sounds.py`. The DRUMS and BASS of STACK 4.19-beta are kept bit for bit; Drum X's own kit
is made by `tools/make_drumx_kit.py` (CC0 1.0, from scratch) and stored by `tools/make_sounds.py` from
`tools/drumx_sounds.json`. Every sound is audio only: no preset data and no code of another firmware. From
Felucca only rendered audio is used, with credit: Felucca by Leo Kuroshita (Hügelton Instruments).

83 sounds, 344.5 KiB (and 4257 B of decoder states): DRUMS 66, BASS 16, KEYS 1.
Stored as IMA ADPCM (4 bits a sample) or, the single cycles, 16-bit PCM; mono. Every sound is brought to the same
loudness (ITU-R BS.1770 K-weighting, the loudest 100 ms at -15.5 dB) with its own peak at -1.0 dBFS at most.

| # | Category | Name | Source | Licence | File | Rate | Length |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | DRUMS | KICK ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Kick.wav` | 22050 Hz | 0.40 s |
| 2 | DRUMS | KICK TIGHT | Maker Hip's own Rock kit | Maker Hip's own | `Rock Kick Tight.wav` | 22050 Hz | 0.30 s |
| 3 | DRUMS | SNARE ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Snare.wav` | 22050 Hz | 0.40 s |
| 4 | DRUMS | SNARE CRACK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Snare Crack.wav` | 22050 Hz | 0.35 s |
| 5 | DRUMS | HAT ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Hat Closed.wav` | 22050 Hz | 0.13 s |
| 6 | DRUMS | OPEN ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Hat Open.wav` | 22050 Hz | 0.40 s |
| 7 | DRUMS | TOM ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Tom Mid.wav` | 22050 Hz | 0.45 s |
| 8 | DRUMS | FLOOR TOM | Maker Hip's own Rock kit | Maker Hip's own | `Rock Tom Floor.wav` | 22050 Hz | 0.50 s |
| 9 | DRUMS | RIDE ROCK | Maker Hip's own Rock kit | Maker Hip's own | `Rock Ride.wav` | 22050 Hz | 0.60 s |
| 10 | DRUMS | KICK HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D KICK.wav` | 22050 Hz | 0.40 s |
| 11 | DRUMS | SNARE HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D SNARE.wav` | 22050 Hz | 0.30 s |
| 12 | DRUMS | CLAP HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D CLAP.wav` | 22050 Hz | 0.33 s |
| 13 | DRUMS | HAT HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D CHAT.wav` | 22050 Hz | 0.20 s |
| 14 | DRUMS | COWBELL HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D COWBELL.wav` | 22050 Hz | 0.35 s |
| 15 | DRUMS | RIM HG | The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments) | CC0 1.0 | `D RIM.wav` | 22050 Hz | 0.08 s |
| 16 | DRUMS | KICK DEEP | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Deep Kit Kick.flac` | 22050 Hz | 0.45 s |
| 17 | DRUMS | SNARE DEEP | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Deep Kit Snare.flac` | 22050 Hz | 0.35 s |
| 18 | DRUMS | KICK STUDIO | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Studio Kit Kick.flac` | 22050 Hz | 0.35 s |
| 19 | DRUMS | CLAP STUDIO | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Studio Kit Clap.flac` | 22050 Hz | 0.30 s |
| 20 | DRUMS | BELL PERC | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Perc Kit Bell.flac` | 22050 Hz | 0.45 s |
| 21 | DRUMS | HAND DRUM | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Hand Drum C4.flac` | 22050 Hz | 0.40 s |
| 22 | DRUMS | PSY KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_kick.wav` | 22050 Hz | 0.50 s |
| 23 | DRUMS | PSY PUNCH | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_punch.wav` | 22050 Hz | 0.38 s |
| 24 | DRUMS | DNB KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `dnb_kick.wav` | 22050 Hz | 0.28 s |
| 25 | DRUMS | SUB KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sub_kick.wav` | 22050 Hz | 0.95 s |
| 26 | DRUMS | KICK 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `kick_909.wav` | 22050 Hz | 0.40 s |
| 27 | DRUMS | HARD KICK | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `hard_kick.wav` | 22050 Hz | 0.34 s |
| 28 | DRUMS | DNB SNARE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `dnb_snare.wav` | 22050 Hz | 0.32 s |
| 29 | DRUMS | DNB SNARE 2 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `dnb_crack.wav` | 22050 Hz | 0.26 s |
| 30 | DRUMS | SNARE 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `snare_909.wav` | 22050 Hz | 0.34 s |
| 31 | DRUMS | GHOST SNARE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `ghost_snare.wav` | 22050 Hz | 0.11 s |
| 32 | DRUMS | RIMSHOT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `rimshot.wav` | 22050 Hz | 0.08 s |
| 33 | DRUMS | CLAP 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `clap_909.wav` | 22050 Hz | 0.40 s |
| 34 | DRUMS | CLAP LONG | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `clap_long.wav` | 22050 Hz | 0.50 s |
| 35 | DRUMS | HAT 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `hat_909.wav` | 22050 Hz | 0.16 s |
| 36 | DRUMS | HAT TIGHT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `hat_tight.wav` | 22050 Hz | 0.09 s |
| 37 | DRUMS | OPEN 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `open_909.wav` | 22050 Hz | 0.55 s |
| 38 | DRUMS | PEDAL HAT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `pedal_hat.wav` | 22050 Hz | 0.12 s |
| 39 | DRUMS | SIZZLE HAT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sizzle_hat.wav` | 22050 Hz | 0.70 s |
| 40 | DRUMS | PSY OPEN | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_open.wav` | 22050 Hz | 0.30 s |
| 41 | DRUMS | RIDE 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `ride_909.wav` | 22050 Hz | 0.90 s |
| 42 | DRUMS | CRASH 909 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `crash_909.wav` | 22050 Hz | 1.00 s |
| 43 | DRUMS | SPLASH | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `splash.wav` | 22050 Hz | 0.55 s |
| 44 | DRUMS | CHINA | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `china.wav` | 22050 Hz | 0.65 s |
| 45 | DRUMS | TOM LOW | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_low.wav` | 22050 Hz | 0.60 s |
| 46 | DRUMS | TOM MID | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_mid.wav` | 22050 Hz | 0.55 s |
| 47 | DRUMS | TOM HIGH | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tom_high.wav` | 22050 Hz | 0.45 s |
| 48 | DRUMS | CONGA HI | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `conga_hi.wav` | 22050 Hz | 0.35 s |
| 49 | DRUMS | CONGA LO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `conga_lo.wav` | 22050 Hz | 0.45 s |
| 50 | DRUMS | BONGO HI | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `bongo_hi.wav` | 22050 Hz | 0.25 s |
| 51 | DRUMS | BONGO LO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `bongo_lo.wav` | 22050 Hz | 0.28 s |
| 52 | DRUMS | TIMBALE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `timbale.wav` | 22050 Hz | 0.30 s |
| 53 | DRUMS | CLAVES | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `claves.wav` | 22050 Hz | 0.15 s |
| 54 | DRUMS | BLOCK HI | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `block_hi.wav` | 22050 Hz | 0.14 s |
| 55 | DRUMS | BLOCK LO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `block_lo.wav` | 22050 Hz | 0.16 s |
| 56 | DRUMS | TRIANGLE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `triangle.wav` | 22050 Hz | 0.50 s |
| 57 | DRUMS | SHAKER | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `shaker.wav` | 22050 Hz | 0.20 s |
| 58 | DRUMS | CABASA | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `cabasa.wav` | 22050 Hz | 0.14 s |
| 59 | DRUMS | TAMBOURINE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `tambourine.wav` | 22050 Hz | 0.34 s |
| 60 | DRUMS | MARACAS | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `maracas.wav` | 22050 Hz | 0.16 s |
| 61 | DRUMS | AGOGO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `agogo.wav` | 22050 Hz | 0.50 s |
| 62 | DRUMS | GUIRO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `guiro.wav` | 22050 Hz | 0.32 s |
| 63 | DRUMS | FINGER SNAP | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `finger_snap.wav` | 22050 Hz | 0.12 s |
| 64 | DRUMS | CHIME | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `chime.wav` | 22050 Hz | 0.55 s |
| 65 | DRUMS | WATER DROP | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `water_drop.wav` | 22050 Hz | 0.35 s |
| 66 | DRUMS | BAMBOO | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `bamboo.wav` | 22050 Hz | 0.30 s |
| 67 | BASS | SUB BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Sub Bass C3.flac` | 22050 Hz | 0.43 s |
| 68 | BASS | SQR BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Sqr Bass C3.flac` | 22050 Hz | 0.34 s |
| 69 | BASS | FAT BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Fat Bass C3.flac` | 22050 Hz | 0.34 s |
| 70 | BASS | WAVE BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Wave Bass C3.flac` | 22050 Hz | 0.41 s |
| 71 | BASS | WOW BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Wow Bass C3.flac` | 22050 Hz | 0.65 s |
| 72 | BASS | FM BASS | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Fm Bass C3.flac` | 22050 Hz | 0.34 s |
| 73 | BASS | ACID | Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank) | rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments) | `Acid C4.flac` | 22050 Hz | 0.44 s |
| 74 | BASS | PUNCH BASS | Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds) | Maker Hip's own | `FM Bass Punch C2.wav` | 22050 Hz | 0.50 s |
| 75 | BASS | SLAP BASS | Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds) | Maker Hip's own | `FM Slap Bass C2.wav` | 22050 Hz | 0.50 s |
| 76 | BASS | GROWL BASS | Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds) | Maker Hip's own | `FM Growl Bass C2.wav` | 22050 Hz | 0.50 s |
| 77 | BASS | FAT SAW | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `fat_saw.wav` | 22050 Hz | 0.34 s |
| 78 | BASS | REESE | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `reese.wav` | 22050 Hz | 0.34 s |
| 79 | BASS | SQR FAT | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sqr_fat.wav` | 22050 Hz | 0.34 s |
| 80 | BASS | PSY ROLL | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `psy_roll.wav` | 22050 Hz | 0.20 s |
| 81 | BASS | SUB 808 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `sub_808.wav` | 22050 Hz | 0.50 s |
| 82 | BASS | ACID 303 | Drum X's own synthesized kit (tools/make_drumx_kit.py) | CC0 1.0 | `acid_303.wav` | 22050 Hz | 0.28 s |
| 83 | KEYS | PIANO | Versilian Studios VCSL by Sam Gossner | CC0 1.0 | `PIANO/03_GPiano_sus_C4_v2_rr1_Player.wav` | 22050 Hz | 1.00 s |

Sources:

- **bank**: Audio rendered by Maker Hip from Felucca's presets (the Burger Studio app's Maker Bank). rendered audio, with credit to Felucca by Leo Kuroshita (Hügelton Instruments). Audio only: no preset data and no code.
- **fm**: Maker Hip's own FM bank (the Burger Studio app's MakerHip FM sounds). Maker Hip's own. Made by Maker Hip's tools/make_fm_bank.py from Maker Hip's own patches.
- **hugelton**: The Hügelton Sample Pack by Leo Kuroshita (Hügelton Instruments). CC0 1.0. Made by running its CC0 script, Felucca's tools/gen_waves.py.
- **rock**: Maker Hip's own Rock kit. Maker Hip's own. Synthesized by Burger Studio's own script (the Burger Studio firmware's assets/burger-kit).
- **synth**: Drum X's own synthesized kit (tools/make_drumx_kit.py). CC0 1.0. Made from scratch by Maker Hip's script: no sample, preset or code of another firmware.
- **vcsl**: Versilian Studios VCSL by Sam Gossner. CC0 1.0. Grand Piano, Kawai (github.com/sgossner/VCSL).
