# DRUM X — 1-CORE: สถาปัตยกรรมหลัก
## Custom Drum Machine Firmware for M-VAVE FM-1
### License: MPL-2.0 | Repo: perawoga2-coder/drumx

---

## 1. ปรัชญาการออกแบบ

Drum X ไม่ใช่ก๊อปปี้ firmware ไหน — เขียนใหม่ทั้งหมด (MPL-2.0)
แต่ศึกษาจุดแข็งของทุกตัวแล้วรวมเป็นสิ่งใหม่:

| แนวคิดที่ดึงมา | จาก firmware | ทำใน Drum X ยังไง |
|----------------|-------------|-------------------|
| Machinedrum-style drum engines (TRX/EFM) | Hortator (45 engines) | เขียน drum synth engine ใหม่ 6 ตัวหลัก (ดู §3) |
| 909/808 + 303 acid ในตัวเดียว | X0X | BASS track (track 8) มี SQR BASS + acid sequencer |
| Generative/self-evolving drums | n001se, KARMA | Generative mode บน hi-hat helper + pattern generator |
| Parameter locks per step | SLOOP, Hortator | ทุก step ล็อค 4 params ได้ |
| Custom WAV samples ลากจาก browser | SLOOP, zp12 | Web editor รับ WAV drops |
| Dark ambient generative | GR!MM | Drone/texture layer (track 7) |
| DX7 FM drums | sloopDX | FM drum engine (1 ใน 6 engines) |
| USB mother/slave | STACK 4.20 | คงไว้จาก STACK |
| ปุ่มกดเหมือน STACK | STACK | เหมือนเดิม 100% |

---

## 2. สถาปัตยกรรม — 8 Layers

```
┌─────────────────────────────────────────────────┐
│                   DRUM X CORE                    │
├─────────────────────────────────────────────────┤
│  Layer 7: OUTPUT                                 │
│  ├── Master bus: Compressor + Limiter            │
│  ├── USB Audio out (stereo)                      │
│  └── Headphone / Line out                        │
├─────────────────────────────────────────────────┤
│  Layer 6: FX BUS                                 │
│  ├── Send A: Reverb (plate/hall/shimmer)         │
│  ├── Send B: Delay (tape/ping-pong/dub)          │
│  ├── Insert: Drive/Distortion per track          │
│  └── Master Filter (LP/HP/BP)                    │
├─────────────────────────────────────────────────┤
│  Layer 5: MIXER                                  │
│  ├── 8 channels: Volume, Pan, Mute, Solo         │
│  ├── Send levels per channel (A/B)               │
│  └── Per-track filter cutoff                     │
├─────────────────────────────────────────────────┤
│  Layer 4: SEQUENCER                              │
│  ├── 64 steps × 8 tracks                         │
│  ├── 4 pattern slots (A/B/C/D) per song          │
│  ├── Parameter locks (4 params per step)          │
│  ├── Probability / Condition per step             │
│  ├── Micro-timing (±23 ticks)                    │
│  ├── Ratchet (1-4 retrigs per step)              │
│  └── Song mode: chain patterns                   │
├─────────────────────────────────────────────────┤
│  Layer 3: TRACK ENGINES (×8 tracks)              │
│  ├── Track 1-6: DRUM ENGINES (เลือก engine ต่อ track) │
│  ├── Track 7: TEXTURE/DRONE (ambient layer)      │
│  └── Track 8: BASS (SQR BASS default + acid seq) │
├─────────────────────────────────────────────────┤
│  Layer 2: SOUND SOURCES                          │
│  ├── 6 Drum Synth Engines (ดู §3)                │
│  ├── Sample Player (CC0 WAV bank)                │
│  ├── FM Drum Engine (2-op + 4-op)                │
│  └── Noise/Texture Generator                     │
├─────────────────────────────────────────────────┤
│  Layer 1: CLOCK & SYNC                           │
│  ├── Internal clock (20-300 BPM)                 │
│  ├── MIDI clock in/out (DIN + USB)               │
│  ├── USB mother/slave link                        │
│  └── BPM Presets (Psytrance/DnB/PsyAmbient)     │
├─────────────────────────────────────────────────┤
│  Layer 0: HAL (Hardware Abstraction)             │
│  ├── FM-1 BSP (felucca-bsp, MPL-2.0)            │
│  ├── Screen driver (128×64 OLED)                 │
│  ├── Knob/Button scanner                          │
│  ├── Audio codec (I2S, 44100 Hz)                 │
│  └── USB-C (audio + MIDI + host)                 │
└─────────────────────────────────────────────────┘
```

---

## 3. Drum Synth Engines — 6 ตัวหลัก (เขียนใหม่ MPL-2.0)

### Engine 1: ANALOG (แนว 808/909)
```
Parameters:
├── TONE      (pitch of body)
├── DECAY     (amplitude envelope)
├── SNAP/CLICK (transient attack)
├── NOISE     (white/metallic/clap)
├── FILTER    (LP sweep)
└── DRIVE     (soft clip → hard clip)

Voices: Kick, Snare, Clap, Rimshot, Tom (Low/Mid/Hi)
```

### Engine 2: FM DRUM (แนว DX/Machinedrum EFM)
```
Parameters:
├── RATIO     (carrier:modulator)
├── FM DEPTH  (modulation index)
├── FEEDBACK  (self-modulation)
├── SWEEP     (pitch envelope depth)
├── DECAY     (amplitude + mod envelope)
└── COLOR     (harmonics / noise mix)

Voices: FM Kick, FM Snare, FM Tom, FM Cymbal, FM Perc, FM Bell
```

### Engine 3: NOISE (แนว hi-hat / cymbal / industrial)
```
Parameters:
├── TONE      (bandpass center freq)
├── WIDTH     (bandpass Q)
├── DECAY     (short → long)
├── METAL     (metallic resonance, comb filter)
├── PITCH     (overall frequency shift)
└── TYPE      (white/pink/metallic/clap burst)

Voices: Closed HH, Open HH, Ride, Crash, Noise Perc
```

### Engine 4: PHYSICAL (แนว Plaits/Elements — percussion modeling)
```
Parameters:
├── MATERIAL  (wood → metal → glass)
├── DAMPING   (ring time)
├── STRIKE    (mallet hardness)
├── SIZE      (resonator size)
├── BRIGHTNESS(spectral tilt)
└── POSITION  (strike position)

Voices: Wood Block, Cowbell, Tabla, Djembe, Metallic Perc, Bell
```

### Engine 5: SAMPLE (CC0 WAV player)
```
Parameters:
├── START     (sample start point)
├── LENGTH    (playback length)
├── PITCH     (semitone + fine)
├── DECAY     (amplitude envelope override)
├── FILTER    (LP/HP)
└── BIT CRUSH (24-bit → 12-bit → 8-bit)

Bank: โหลด WAV ผ่าน web editor (16 slots)
```

### Engine 6: TEXTURE (สำหรับ track 7 — ambient/drone)
```
Parameters:
├── DENSITY   (grain density / noise rate)
├── PITCH     (base frequency)
├── SPREAD    (stereo width)
├── MOVEMENT  (LFO → pitch/filter)
├── DECAY     (long envelope)
└── CHARACTER (clean → granular → feedback)

ใช้เป็น: atmospheric layer, risers, sweeps, drones
```

---

## 4. Sequencer Architecture

### 4.1 Step Data Structure (per step)
```c
typedef struct {
    uint8_t  note;          // MIDI note (drum map)
    uint8_t  velocity;      // 0-127
    uint8_t  probability;   // 0-100% (100 = always)
    uint8_t  condition;     // FILL, 1:2, 1:3, 1:4, NOT_FILL
    int8_t   micro_timing;  // -23 to +23 ticks
    uint8_t  ratchet;       // 0=off, 1-4 retrigs
    uint16_t param_lock[4]; // 4 lockable parameters
} DrumStep;
```

### 4.2 Pattern Structure
```c
typedef struct {
    DrumStep steps[64];       // 64 steps
    uint8_t  length;          // 1-64 (per-track length!)
    uint8_t  engine_id;       // which engine on this track
    uint8_t  engine_preset;   // preset within engine
    uint8_t  swing;           // 50-75%
    uint8_t  send_a;          // reverb send
    uint8_t  send_b;          // delay send
} TrackPattern;

typedef struct {
    TrackPattern tracks[8];   // 8 tracks
    uint16_t     bpm;         // 20-300
    uint8_t      slot_id;     // A/B/C/D
} PatternSlot;

typedef struct {
    PatternSlot  slots[4];    // 4 patterns per song
    uint8_t      chain[16];   // song mode: chain order
    uint8_t      chain_len;
} Song;
```

### 4.3 Pattern Slot Control
- กด SEQ ค้าง 5 วินาที → เข้า Slot Mode
- หมุน knob เลือก slot A/B/C/D
- เปลี่ยน slot ได้ทันทีแบบ seamless (quantize to bar)

---

## 5. BPM Presets

| ปุ่ม (ใน BPM Preset mode) | สไตล์ | BPM | Swing |
|---------------------------|-------|-----|-------|
| Key 1 | Psy Ambient Slow | 90 | 50% |
| Key 2 | Psy Ambient Mid | 110 | 50% |
| Key 3 | Dark Ambient | 70 | 50% |
| Key 4 | Downtempo | 100 | 55% |
| Key 5 | Techno | 130 | 50% |
| Key 6 | Hard Techno | 145 | 50% |
| Key 7 | Psytrance | 142 | 50% |
| Key 8 | Fast Psytrance | 150 | 50% |
| Key 9 | DnB | 174 | 50% |
| Key 10 | Fast DnB | 180 | 50% |

---

## 6. ปุ่มกด — เหมือน STACK 100%

```
[ปุ่มหลัก — layout เหมือน STACK]

PLAY/STOP    — start/stop sequencer
REC          — toggle recording
SEQ          — sequencer page (ค้าง 5s = slot mode)
ARP          — ค้าง 5s = hi-hat helper
EDIT         — edit current track/step
FX           — effects page
GLO          — global settings (page 2 = USB host)
SHIFT        — modifier

[White keys]  — trigger drums / enter steps
[Black keys]  — select track (1-8) / functions
[Knobs ×4]   — context-sensitive (engine params / mixer / FX)
```

---

## 7. Hi-Hat Helper (กด ARP ค้าง 5 วินาที)

```
┌─────────────────────────────────────┐
│         HI-HAT HELPER               │
├─────────────────────────────────────┤
│ Style:  [DnB] [Techno] [Psy] [Free] │
│                                      │
│ DnB:    generates typical DnB        │
│         offbeat hat patterns         │
│         at current BPM               │
│                                      │
│ Techno: 16th-note closed hats        │
│         with accent control          │
│                                      │
│ Psy:    rolling 16ths with           │
│         open hat on offbeats         │
│                                      │
│ Free:   generative — evolves         │
│         with probability + ratchet   │
│                                      │
│ Knob 1: Density (sparse → dense)     │
│ Knob 2: Openness (closed → open)     │
│ Knob 3: Complexity (simple → chaos)  │
│ Knob 4: Velocity Variance            │
│                                      │
│ กด PLAY = preview                    │
│ กด REC  = write to hi-hat track      │
└─────────────────────────────────────┘
```

---

## 8. USB Mother/Slave (จาก STACK 4.20)

```
Mode (GLO page 2):
├── MOTHER: Drum X ส่ง clock + transport ไปอีก FM-1
├── SLAVE:  Drum X รับ clock จาก FM-1 ตัวอื่น
└── THRU:   ส่งต่อ MIDI (ใช้กับ Burger app hub)

USB-C connection:
├── Audio: stereo out (class-compliant USB audio)
├── MIDI:  clock + notes + CC
└── Host:  เมื่อเป็น MOTHER, FM-1 จ่ายไฟ+sync ให้อีกตัว
```

---

## 9. Sound Bank — CC0/Redistributable เท่านั้น

### Built-in Synth Sounds (สร้างจาก engines):
- 6 engines × ~10 presets = **~60 drum presets**
- จัดกลุ่มตามสไตล์:
  - **TECHNO KIT** (analog kick/snare/hats + FM perc)
  - **HARD KIT** (distorted kicks, industrial snares, metallic)
  - **PSY KIT** (tight kick, rolling hats, FM bells)
  - **AMBIENT KIT** (soft physical perc, textures, drones)
  - **808 KIT** (classic analog emulation)
  - **909 KIT** (punchy analog emulation)
  - **WORLD KIT** (physical modeling: tabla, djembe, wood)
  - **ACID KIT** (techno kit + SQR BASS on track 8)

### Sample Bank (CC0 WAV, โหลดมาจากแหล่งฟรี):
- แหล่ง: VSCO-2 CE (CC0), VCSL (CC0), Freesound CC0
- 16 slots สำหรับ user WAV
- โหลดผ่าน web editor (Chrome/Edge, USB)

---

## 10. FX Chain

```
Per Track:
├── Drive (off / soft / hard / destroy)
├── Filter (LP/HP/BP, cutoff, resonance)
└── Send A/B levels

FX Bus A — REVERB:
├── Type: Plate / Hall / Shimmer
├── Size, Decay, Damping, Mix

FX Bus B — DELAY:
├── Type: Tape / Ping-pong / Dub
├── Time (sync to BPM), Feedback, Filter, Mix

Master Bus:
├── Compressor (threshold, ratio, attack, release)
├── Master Filter (LP/HP sweep — for builds/breakdowns)
└── Limiter (always on, -0.3 dB ceiling)
```

---

## 11. Web Editor (Chrome/Edge, USB)

```
Tabs:
├── KITS      — select/edit drum kit, adjust engine params
├── SAMPLES   — drag & drop WAV files (16 slots)
├── PATTERNS  — visual step editor (like Hortator's)
├── MIXER     — volume/pan/sends per track
├── FX        — reverb/delay/drive settings
├── GLOBAL    — BPM, swing, USB mode, MIDI channel
└── BACKUP    — save/load projects as JSON
```

---

## 12. Memory Map (flash budget)

```
Total firmware slot: ~448 KB (FM-1 constraint)

├── Core firmware code:     ~200 KB
├── Drum engine code:       ~80 KB
├── Sequencer + song:       ~30 KB
├── FX (reverb/delay/comp): ~40 KB
├── USB host/MIDI:          ~25 KB
├── Web editor interface:   ~20 KB
├── Sample bank (CC0 WAV):  ~40 KB (ตัดเสียงซ้ำแล้ว)
├── Preset data:            ~8 KB
└── Reserve:                ~5 KB
                            ───────
                            ~448 KB
```

---

*DRUM X 1-CORE — Architecture Stem v1.0*
*สร้างจากฐาน STACK + วิจัยจาก 12 custom firmwares*
*MPL-2.0 | เขียนใหม่ทั้งหมด ไม่ก๊อปปี้ GPL code*
