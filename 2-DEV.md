# DRUM X — 2-DEV: ส่วนที่กำลังพัฒนา
## รอบงาน + รายละเอียดเชิงเทคนิค

---

## รอบงาน (Development Rounds)

### Round 1: Skeleton ✅ (เสร็จแล้ว — ก๊อปโครงจาก STACK)
- โครงไฟล์ C จาก STACK
- Build system, flash script
- หน้าจอ start screen (ใช้ของ STACK เดิม)

### Round 2: Drum Engine Core 🔧 (ปัจจุบัน)
สร้าง 6 drum synth engines ใหม่:

#### Engine 1: ANALOG — เขียนก่อน (พื้นฐานที่สุด)
```c
// Core synthesis blocks ที่ต้องเขียน:
//
// 1. Pitch envelope (exponential decay)
//    - start_freq → end_freq ใน decay_time
//    - ใช้สำหรับ kick body, tom
//
// 2. Noise generator
//    - white noise (LFSR)
//    - filtered burst (สำหรับ snare, clap)
//    - metallic (ring mod / comb filter สำหรับ hat)
//
// 3. Transient click
//    - 1-sample impulse หรือ short sine burst
//    - ควบคุม attack sharpness
//
// 4. Amplitude envelope
//    - attack (0-5ms) + decay (5ms-5s)
//    - linear หรือ exponential
//
// 5. Drive/saturation
//    - soft clip: tanh(x * gain)
//    - hard clip: clamp
//
// 6. Output filter
//    - 2-pole SVF (LP/HP/BP)
//    - cutoff + resonance

// วิธี mix สำหรับแต่ละเสียง:
// KICK  = pitch_env(sine) + click + drive
// SNARE = pitch_env(sine) + noise_burst + drive
// CLAP  = noise_burst × 3 (staggered) + reverb tail
// HAT   = metallic_noise + bandpass + amp_env
// TOM   = pitch_env(sine) + slight_noise
// RIM   = short_click + bandpass_ring
```

#### Engine 2: FM DRUM
```c
// FM drum synthesis:
//
// carrier = sin(2π * fc * t)
// modulator = sin(2π * fm * t) * index
// output = sin(2π * fc * t + modulator)
//
// FM Kick:
//   fc = 50-80 Hz, fm = fc * ratio (1.0-3.0)
//   index envelope: sharp attack → fast decay
//   pitch envelope: 200 Hz → 50 Hz
//
// FM Snare:
//   fc = 180-250 Hz, ratio = irrational (1.47, 2.37)
//   noise mix = 40-70%
//
// FM Cymbal/Hat:
//   6 detuned operators (inharmonic ratios)
//   e.g. ratios: 1.0, 1.4, 1.84, 2.0, 3.0, 4.57
//   amplitude decay: short (hat) / long (cymbal)
//
// FM Bell:
//   ratio = simple integers (1:2, 2:3, 1:3)
//   long decay, low index → clean bell tone
```

#### Engine 3: NOISE — ต่อจาก ANALOG
```c
// Hat/Cymbal synthesis ที่ซับซ้อนกว่า ANALOG:
//
// signal chain:
// noise_source → bandpass_bank → comb_filter → amp_env
//
// noise types:
//   WHITE:    standard LFSR
//   METALLIC: ring_mod(square_1, square_2) ← แบบ 808
//   DIGITAL:  bit-crushed noise
//   CLAP:     multiple noise bursts, staggered 1-3ms
//
// comb filter = metallic resonance
//   delay = 1/freq (ยิ่ง freq สูง ยิ่งเป็นโลหะ)
//   feedback = 0.0 (noise) → 0.95 (ringing metal)
```

#### Engine 4: PHYSICAL — ใช้ waveguide / modal synthesis
```c
// Modal synthesis (ง่ายกว่า Mutable Elements):
//
// N resonant modes (4-8 ต่อเสียง):
// output = sum( Ai * sin(2π * fi * t) * exp(-di * t) )
//
// fi = mode frequencies (depends on MATERIAL)
//   wood:  f, 2.76f, 5.40f, 8.93f
//   metal: f, 2.0f, 3.0f, 4.0f, 5.0f (harmonic)
//   glass: f, 2.32f, 4.52f (inharmonic)
//
// Ai = amplitude per mode (BRIGHTNESS controls rolloff)
// di = damping per mode (DAMPING parameter)
//
// Exciter = short noise burst (STRIKE controls duration/spectrum)
// SIZE = scales all fi together (small = high, big = low)
```

#### Engine 5: SAMPLE — WAV player
```c
// Simple sample playback:
// - WAV buffer ใน flash (16 slots, shared ~40KB)
// - Pitch shift ด้วย linear interpolation
// - Variable start point + length
// - Bit crush: right-shift samples
//
// สำคัญ: ต้อง convert WAV เป็น:
//   - Mono, 16-bit signed PCM
//   - 44100 Hz (หรือ resample ตอน load)
//   - Trim silence ให้สั้นที่สุด
//
// Web editor ทำ conversion ฝั่ง browser (AudioContext API)
```

#### Engine 6: TEXTURE — ambient/drone
```c
// Grain-based texture generator:
// - N grains (4-8) ทำงานพร้อมกัน
// - แต่ละ grain = short windowed sine/noise
// - DENSITY = grains per second (1-50)
// - SPREAD = random pan per grain
// - MOVEMENT = LFO → grain pitch (slow modulation)
//
// Alternative mode: filtered feedback noise
// - noise → filter → delay → feedback loop
// - CHARACTER controls feedback amount
// - ได้เสียง drone, atmosphere, evolving texture
```

### Round 3: Pattern Slots 📋
- ระบบ 4 slots (A/B/C/D) per song
- กด SEQ ค้าง 5s → slot mode → knob เลือก
- Seamless switching (quantize to next bar)
- Song chain: เรียง slot ตามลำดับ

### Round 4: Synth Bass 📋
- SQR BASS บน track 8 (default)
- Square wave + sub octave
- Filter envelope (acid style)
- Slide/glide per step
- Accent per step

### Round 5: Hi-Hat Helper 📋
- กด ARP ค้าง 5s เข้า mode
- 4 styles: DnB / Techno / Psy / Free(generative)
- Knobs: Density, Openness, Complexity, Velocity Variance
- Preview + write to track

### Round 6: Extended FX 📋
- Reverb (plate/hall/shimmer)
- Delay (tape/ping-pong/dub)
- Per-track drive
- Master compressor
- Master filter sweep

### Round 7: Web Editor 📋
- Chrome/Edge USB WebMIDI/WebUSB
- Tabs: Kits, Samples, Patterns, Mixer, FX, Global, Backup

### Round 8: USB Mother/Slave 📋
- จาก STACK 4.20 — adapt ให้ทำงานกับ drum tracks
- Mother ส่ง clock + pattern sync
- Slave ตาม + offset tracks ได้

---

## C File Structure

```
drumx/
├── src/
│   ├── main.c                  // entry, init, main loop
│   ├── hal/
│   │   ├── bsp.h               // FM-1 hardware (felucca-bsp MPL-2.0)
│   │   ├── audio.c/.h          // I2S codec driver
│   │   ├── display.c/.h        // OLED 128×64
│   │   ├── controls.c/.h       // knobs + buttons scanner
│   │   └── usb.c/.h            // USB audio + MIDI + host
│   ├── engine/
│   │   ├── engine.h            // common engine interface
│   │   ├── analog.c/.h         // Engine 1: ANALOG
│   │   ├── fm_drum.c/.h        // Engine 2: FM DRUM
│   │   ├── noise.c/.h          // Engine 3: NOISE
│   │   ├── physical.c/.h       // Engine 4: PHYSICAL
│   │   ├── sample.c/.h         // Engine 5: SAMPLE
│   │   └── texture.c/.h        // Engine 6: TEXTURE
│   ├── seq/
│   │   ├── sequencer.c/.h      // step sequencer core
│   │   ├── pattern.c/.h        // pattern slot management
│   │   ├── song.c/.h           // song mode / chain
│   │   ├── clock.c/.h          // tempo + sync + MIDI clock
│   │   └── hihat_helper.c/.h   // generative hi-hat
│   ├── fx/
│   │   ├── reverb.c/.h         // plate/hall/shimmer
│   │   ├── delay.c/.h          // tape/pingpong/dub
│   │   ├── drive.c/.h          // per-track saturation
│   │   ├── filter.c/.h         // SVF (LP/HP/BP)
│   │   └── compressor.c/.h     // bus compressor + limiter
│   ├── mixer/
│   │   └── mixer.c/.h          // 8-ch mix + sends + master
│   ├── ui/
│   │   ├── pages.c/.h          // screen page system
│   │   ├── page_seq.c          // sequencer view
│   │   ├── page_kit.c          // drum kit edit
│   │   ├── page_fx.c           // FX settings
│   │   ├── page_mix.c          // mixer view
│   │   ├── page_glo.c          // global / USB host
│   │   └── page_bpm.c          // BPM presets
│   ├── data/
│   │   ├── presets.c/.h        // factory presets (kits)
│   │   ├── samples.c/.h        // CC0 WAV data
│   │   └── wavetables.c/.h     // single-cycle waves for bass
│   └── usb_host/
│       └── mother_slave.c/.h   // USB mother/slave link
├── web/
│   ├── editor/                 // web editor (HTML/JS)
│   └── installer/              // firmware installer page
├── docs/
│   └── manual.md
├── LICENSE                     // MPL-2.0
└── README.md
```

---

## Audio Pipeline (per sample callback, 44100 Hz)

```
1. Clock tick → advance sequencer
2. For each of 8 tracks:
   a. Check if step triggers
   b. If trigger: start voice on assigned engine
   c. Engine renders N samples into track buffer
   d. Apply per-track drive
   e. Apply per-track filter
   f. Send to mixer channel
3. Mixer sums 8 channels → stereo bus
4. Send buses:
   a. Sum send_a contributions → reverb → add to bus
   b. Sum send_b contributions → delay → add to bus
5. Master compressor → master filter → limiter
6. Output to I2S (line/phones) + USB audio
```

---

## Priority: อะไรทำก่อน

```
[MUST — ไม่มีไม่ได้]
├── Engine 1 (ANALOG) — kick/snare/hat พื้นฐาน
├── Engine 3 (NOISE) — hi-hat/cymbal
├── Sequencer core (64 steps, 8 tracks)
├── Mixer (volume/mute)
├── Clock + BPM
└── Basic UI (seq page, kit page)

[SHOULD — สำคัญมาก]
├── Engine 2 (FM DRUM)
├── Engine 5 (SAMPLE player)
├── Pattern slots (A/B/C/D)
├── Parameter locks
├── FX (reverb + delay)
├── Drive per track
└── BPM presets

[NICE — ทำให้ดีขึ้น]
├── Engine 4 (PHYSICAL)
├── Engine 6 (TEXTURE)
├── Hi-hat helper
├── Song mode
├── Micro-timing + ratchet
├── Probability/conditions
├── Web editor
└── USB mother/slave
```

---

*DRUM X 2-DEV — Development Guide v1.0*
