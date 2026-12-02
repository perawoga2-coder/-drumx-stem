# DRUM X — 3-NEXT: สิ่งที่พร้อมย้ายเข้า CORE เมื่อทดสอบแล้ว

---

## พร้อมย้ายเข้า CORE (ทดสอบแล้ว / ตัดสินใจแล้ว)

### ✅ ตัดเสียงซ้ำ — ประหยัด flash
- ตัด CRASH ROCK
- ตัด 5 single-cycle sounds: VOX/GLASS/BRASS/REED/ORGAN HG
- คง PIANO ไว้ (tests depend on it)
- ที่ว่างที่ได้ → ใช้สำหรับ USB host mode code

### ✅ USB Mother/Slave — ready to port
- Code จาก STACK 4.20 (GLO page 2)
- Adapt: drum-specific — ส่ง pattern sync + drum triggers
- ต้องทดสอบ: latency ระหว่าง 2 FM-1 units

---

## รอทดสอบ / รอตัดสินใจ

### 🔄 Generative Pattern Mode
- แนวคิดจาก n001se + KARMA generators
- ระบบ: สุ่ม step probability + velocity variation ตาม "chaos" knob
- ใช้ Euclidean rhythms เป็นฐาน
- ต้องตัดสินใจ: เป็น mode แยก หรือ รวมใน sequencer ปกติ

### 🔄 Mutable Instruments Grids Integration
- Hortator ใช้ Grids ของ Mutable Instruments (open source)
- Drum X เขียน pattern generator ใหม่ในสไตล์เดียวกัน (ไม่ก๊อปปี้ GPL code)
- Grids-style: 2D map ของ drum patterns, หมุน knob เปลี่ยนสไตล์
- ต้องตัดสินใจ: จะใส่ไหม / ใส่ตรงไหนใน UI

### 🔄 Live Looping Mode
- บันทึก performance แบบ real-time (ไม่ใช่ step entry)
- Quantize options: off / 1/16 / 1/8
- Overdub: เพิ่มเสียงทับ loop เดิม
- ต้องทดสอบ: latency ของ real-time recording บน FM-1

### 🔄 Sample Chopping
- แนวคิดจาก zp12 / PIGEON (SP-404 style)
- โหลด WAV ยาว → chop เป็น slices → map ลง pads
- ต้องตัดสินใจ: flash budget พอไหม

### 🔄 LFO System
- Per-track LFO (1 ต่อ track)
- Destinations: filter cutoff, pitch, volume, pan, engine param
- Shapes: sine, triangle, square, random (S&H)
- Sync to BPM divisions
- แนวคิดจาก Hortator (8 LFOs per pattern)

### 🔄 Beat Repeat / Stutter
- แนวคิดจาก n001se + Hortator
- กดปุ่มค้าง → loop ส่วนที่กำลังเล่นซ้ำ
- Division: 1/2, 1/4, 1/8, 1/16, 1/32
- ใช้เป็น live performance effect

### 🔄 Resonator Effect
- แนวคิดจาก Hortator
- Tuned resonator หลัง drum sound → เพิ่ม tonal character
- ใช้สำหรับ: metallic hits, melodic percussion, bass enhancement

---

## ไอเดียจาก Firmware อื่นที่น่าสนใจ — ยังไม่ตัดสินใจ

### 💡 DX7 Patch Import (.syx)
- จาก sloopDX: โหลด DX7 bank → ใช้เป็น FM drum preset
- ข้อดี: มี thousands of .syx patches ฟรีบนเน็ต
- ข้อเสีย: ต้องเขียน 6-op FM renderer (ใช้ flash เยอะ)

### 💡 Bluetooth MIDI
- จาก Hortator 0.16.0: experimental BLE MIDI
- ข้อดี: wireless control จาก iPad/phone
- ข้อเสีย: latency, battery drain

### 💡 C64 SID Engine
- จาก Melodee: frame-rate chip models
- ข้อดี: unique lo-fi character
- ข้อเสีย: niche use case, flash cost

### 💡 Recorded Choir/Voice Samples
- จาก GR!MM: dark ambient choirs
- ข้อดี: atmospheric, unique
- ข้อเสีย: flash-heavy, เฉพาะทาง

### 💡 Acid Sequencer (แยกจาก bass track)
- จาก X0X: dedicated 303-style sequencer with slide/accent
- Drum X มี SQR BASS บน track 8 แล้ว
- ต้องตัดสินใจ: ทำ acid seq แบบเต็ม หรือ simple note seq พอ

---

## แหล่ง Sounds ที่ต้องเตรียม (CC0 / redistributable)

### Priority 1 — ใช้ทันที
| ชื่อ | ลิงก์ | ใช้ทำอะไร |
|------|-------|----------|
| VSCO-2 CE | CC0 | percussion one-shots |
| VCSL | CC0 | percussion, metallic hits |
| Freesound.org | CC0 tagged | ambient textures, industrial hits |

### Priority 2 — เตรียมสำหรับ sample bank
| ชื่อ | ลิงก์ | ใช้ทำอะไร |
|------|-------|----------|
| BPB Cassette 808/909 | free, royalty-free | classic kit reference |
| Goldbaby freebies | free, royalty-free | lo-fi character drums |
| Samples From Mars (free packs) | free, royalty-free | 808/909/Synare/SP1200 |

### Priority 3 — style-specific packs
| สไตล์ | แหล่ง | หมายเหตุ |
|--------|-------|---------|
| Psytrance | Function Loops free, Ghosthack Kicks | ต้องเช็ค license ว่า redistributable |
| Hard Techno | Diode Eins Hymenoptera | 100% royalty-free |
| Dark Ambient | Glitch Labs (itch.io) | pay-what-you-want, เช็ค redistribute |

**หมายเหตุ:** "Royalty-free" ≠ "redistributable" เสมอไป
- CC0 = ใช้ได้เลย, ใส่ใน firmware ได้
- Royalty-free = ใช้ในเพลงได้ แต่อาจห้าม redistribute ใน firmware
- ต้องเช็ค license ทุกตัวก่อนใส่ใน firmware release

---

## Burger App Integration (อนาคต)

### Drum X + Burger Studio App
- Burger app เป็น hub: เชื่อม FM-1 หลายตัว
- Drum X ส่ง audio USB → Burger app บันทึก/mix
- 24-48 bit recording อยู่ฝั่ง Burger app (ไม่ใช่ใน FM-1)
- Burger app อาจมี:
  - Extended sample library (ไม่จำกัด flash)
  - Visual pattern editor (จอใหญ่กว่า)
  - Kit designer with drag & drop
  - Export patterns as MIDI file

---

*DRUM X 3-NEXT — Future Features v1.0*
*ทุกอย่างในไฟล์นี้ยังไม่ใช่ final — รอทดสอบ/ตัดสินใจ*
