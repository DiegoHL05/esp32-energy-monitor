# Build log

Session notes from my notebook, S01–S09, in the order I worked. The full notebook, with hand-drawn diagrams, is in [`notebook.pdf`](notebook.pdf). Problems are numbered P-01 to P-11 and each has its own GitHub Issue.

Method for every session: **predict → build → measure → compare → record.**

| Session | Step | Dates | Key result | Problems |
|---|---|---|---|---|
| [S01](#s01--step-0-preparation) | 0 · Preparation | 24 Oct | Iron 12.9 Ω → 9.85 A reference | P-01, P-03 |
| [S02](#s02--step-1-board-alive) | 1 · Board alive | 24 Oct | Pot sweeps 0–4080 on GPIO 34, Wi-Fi −87 dBm | P-02, P-04 |
| [S03](#s03--step-2-bias-circuit) | 2 · Bias circuit | 24 Oct | Midpoint 1.60 V (−3% vs 1.65 V) | P-05 |
| [S04](#s04--step-31-33-clamp-hardware) | 3.1–3.3 · Clamp hardware | 24 Oct – 26 Nov | Coil 36.7 Ω, rows 40 and 42 | P-06 |
| [S05](#s05--step-34-36-waveform-rms-emonlib) | 3.4–3.6 · Waveform, RMS, EmonLib | 26–27 Nov | RMS test 707.11 = expected | P-11 |
| [S06](#s06--step-41-43-sheet--monitor) | 4.1–4.3 · Sheet + monitor | 27 Nov | HTTP 200, a row every 10 s | – |
| [S07](#s07--step-44-46-noise--calibration) | 4.4–4.6 · Noise + calibration | 27–28 Nov | +320% → **+0.5%**, 3-pass ratio 2.82 | P-07, P-08 |
| [S08](#s08--step-5-oled) | 5 · OLED | 28 Nov | Found at 0x3C, 0.47 A / 60 W | P-09 |
| [S09](#s09--step-6-tv-log) | 6 · TV log | 28 Nov – 1 Dec | 0.195 kWh/day vs 135 W plate | P-10 |

---

## S01 · Step 0: Preparation

**Dates:** 24/10/26 – 24/10/26 · **Groups:** Orange (tools), Purple (controller)

**Goal:** set up the tools and measure the reference numbers.

**Predictions**
- Resistors about 10 kΩ ± 5%.
- Iron about 1,200 W, so R ≈ 127² ÷ 1,200 ≈ 13 Ω.
- The LED blinks once a second.

**Measurements**
- Resistors: 9.64 kΩ.
- Iron: 12.9 Ω, after it first read anywhere from 12 to 28 Ω (P-01).
- Blink: on.

**Comparisons**
- Resistors: 9.64 vs 10 kΩ = −3.6%, inside the ±5% tolerance.
- Iron: 12.9 vs 13 Ω predicted = −1%.
- Current reference: I = 127 V ÷ 12.9 Ω = **9.85 A**.

**Problems:** P-01 (unstable iron reading), P-03 (upload failed on COM3).

**Learned:** press the probes firmly, because loose contact gives jumping resistance readings.

**Commit:** `Step 0: first upload (Blink)` · **Sketch:** [`01_blink`](../firmware/01_blink/01_blink.ino)

![Inventory](../media/step-0-prep/0.0-inventory.png)
![Iron measured](../media/step-0-prep/0.6-iron-measured.jpg)

All photos: [`media/step-0-prep`](../media/step-0-prep)

---

## S02 · Step 1: Board alive

**Dates:** 24/10/26 – 24/10/26 · **Groups:** Purple, Grey (platform), Green (potentiometer)

**Goal:** read the potentiometer on GPIO 34 and connect to Wi-Fi.

**Predictions**
- The potentiometer sweeps 0–4095.
- Wi-Fi connects within 20 s.

**Measurements**
- Potentiometer: 0–4080 counts.
- Wi-Fi connected, RSSI −87 dBm.

**Comparisons**
- The potentiometer covers the full range (4080 of 4095).
- Wi-Fi connected, though −87 dBm is a weak signal.

**Problems:** P-02 (ESP32 too wide for the breadboard), P-04 (reading stuck at 0.142 V).

**Learned:** one row off on the breadboard means no connection at all.

**Commit:** `Step 1: potentiometer reads on GPIO 34; Wi-Fi connects` · **Sketches:** [`02_adc_read`](../firmware/02_adc_read/02_adc_read.ino), [`03_wifi`](../firmware/03_wifi/03_wifi.ino)

![Step 1 diagram](../media/step-1-board-alive/step1-diagram.png)
![ESP32 too wide (P-02)](../media/step-1-board-alive/1.1-p02-too-wide.jpg)
![Serial plotter](../media/step-1-board-alive/1.4-serial-plotter.png)

All photos: [`media/step-1-board-alive`](../media/step-1-board-alive)

---

## S03 · Step 2: Bias circuit

**Dates:** 24/10/26 – 24/10/26 · **Groups:** Green (bias), Grey, Orange

**Goal:** hold D34 at a midpoint of about 1.65 V, so the AC wave from the clamp can swing up and down without going below 0 V.

**Predictions**
- Two equal 10 kΩ resistors split 3.3 V in half: 1.65 V.
- The ESP32 reads about 2,048 counts.

**Measurements**
- Multimeter at row 30: 3.23 V at first (P-05), then **1.60 V**.
- ESP32 with the formula (counts × 3.3 ÷ 4095): 1.457 V.
- ESP32 with `analogReadMilliVolts`: 1.667 V.

**Comparisons**
- 1.60 vs 1.65 V = −3%.
- The formula reads 9% low; `analogReadMilliVolts` reads 4% high.

**Problem:** P-05 (midpoint 3.23 V: the bottom resistor wasn't reaching ground).

**Learned:** the ESP32's analog input isn't linear, so the code uses `analogReadMilliVolts`, which applies the chip's own correction.

**Commit:** `Step 2: bias midpoint 1.60 V (closes P-05)` · **Sketch:** [`02_adc_read`](../firmware/02_adc_read/02_adc_read.ino)

![Step 2 diagram](../media/step-2-bias/step2-diagram.png)
![Midpoint 3.23 V (P-05)](../media/step-2-bias/2.2-p05-midpoint-3v23.jpg)
![Midpoint 1.60 V](../media/step-2-bias/2.2-midpoint-1v60.jpg)

All photos: [`media/step-2-bias`](../media/step-2-bias)

---

## S04 · Step 3.1–3.3: Clamp hardware

**Dates:** 24/10/26 – 26/11/26 · **Groups:** Blue (sensing), Red (mains), Orange

**Goal:** wire the jack and the clamp, and fit the clamp on one wire of the cord.

**Predictions**
- Two of the jack pins show the clamp coil (tens of ohms).
- The clamp closes around the line splitter.

**Measurements** (jack pins, resistance)

| Pins | Reading |
|---|---|
| 40–42 | 36.7 Ω |
| 40–43 | 36.7 Ω |
| 42–43 | 0.5 Ω |
| 40–41, 41–42, 41–43 | open (meter shows 1) |

- Coil pins: **rows 40 and 42**. Row 41 isn't connected.
- The clamp did not fit the splitter (P-06).

**Comparisons**
- The coil was found as predicted.
- The fit failed, so I replaced the splitter with a flat 16 AWG / 13 A extension cord with one wire separated.

**Problem:** P-06 (clamp doesn't fit the splitter bar).

**Learned:** check physical sizes before buying (13 mm clamp opening vs the splitter's bar).

**Commit:** `Step 3: jack and clamp wired; flat cord (closes P-06)`

![Step 3 diagram](../media/step-3-clamp/step3-diagram.png)
![Jack pins](../media/step-3-clamp/3.1-jack-pins.jpg)
![Clamp not closing (P-06)](../media/step-3-clamp/3.3-p06-clamp-not-closing.jpg)
![Clamp on the cord](../media/step-3-clamp/3.3-clamp-on-cord.jpg)

---

## S05 · Step 3.4–3.6: Waveform, RMS, EmonLib

**Dates:** 26/11/26 – 27/11/26 · **Groups:** Blue, Red, Purple

**Goal:** see the AC wave and calculate amps two ways.

**Predictions**
- Wave swing: 9.85 A × 1.414 ÷ 30 = 0.46 V peak, about ±575 counts.
- RMS of a 1000-amplitude test sine = 1000 ÷ √2 = 707.11.
- About 0 A with no load.

**Measurements**
- No sine wave at first (P-11), then about ±520 counts.
- RMS test: 707.11.
- No load: 0.63 A with my RMS code, 0.57 A with EmonLib.

**Comparisons**
- Wave swing −10% vs prediction.
- The RMS maths matches exactly.
- The no-load readings are noise (about 0.6 A), not 0.

**Problem:** P-11 (no sine wave in Step 3.4).

**Learned**
- Test code on a known input first.
- Noise looks like current.
- The iron has no switch, so plugging it in and unplugging it is its on/off.

**Commit:** `Step 3: raw wave, manual RMS, EmonLib (closes P-11)` · **Sketches:** [`04_raw_waveform`](../firmware/04_raw_waveform/04_raw_waveform.ino), [`05_rms_manual`](../firmware/05_rms_manual/05_rms_manual.ino), [`06_emonlib`](../firmware/06_emonlib/06_emonlib.ino)

![No sine wave (P-11)](../media/step-3-clamp/3.4-no-sine-1.png)
![Iron sine wave](../media/step-3-clamp/3.4-waveform-iron.png)
![RMS test 707.11](../media/step-3-clamp/3.5-rms-test-707.png)

All photos: [`media/step-3-clamp`](../media/step-3-clamp)

---

## S06 · Step 4.1–4.3: Sheet + monitor

**Dates:** 27/11/26 – 27/11/26 · **Groups:** Purple

**Goal:** log to Google Sheets every 10 s.

**Prediction:** HTTP 200 and a new row every 10 s.

**Measurements:** HTTP 200; rows arriving.

**Comparison:** as predicted.

**Learned:** `secrets.h` keeps the Wi-Fi password and script link out of GitHub; `secrets.example.h` shows what to fill in.

**Commit:** `Step 4: monitor logs to Google Sheets` · **Sketch:** [`07_monitor`](../firmware/07_monitor/07_monitor.ino)

![Sheet HTTP 200](../media/step-4-calibrate-log/4.3-monitor-sheet-http200.png)

---

## S07 · Step 4.4–4.6: Noise + calibration

**Dates:** 27/11/26 – 28/11/26 · **Groups:** Blue, Red, Purple

**Goal:** read within 5% of the 9.85 A reference, and prove that passing the wire through the clamp 3 times multiplies the signal by 3.

**Predictions**
- Calibration factor (CAL) about 30, the clamp's rating.
- 3 passes give a ratio of 3.

**Measurements**

| Stage | Reading | Error vs 9.85 A |
|---|---|---|
| First run (P-07) | 41.5 A | +320% |
| Noise measured, before calibration | 8.03 A | −18.5% |
| After calibration (CAL = 31.6) | **9.90 A** | **+0.5%** |

- Noise floor: 0.019 V.
- 3 passes: 27.94 A, a ratio of **2.82**, reached after P-08.

**Comparisons**
- CAL 31.6 is 5% from the rated 30.
- The ratio is 6% under 3, because the ESP32's input reads slightly low near the top of its range.

**Problems:** P-07 (41.5 A reading, 320% error), P-08 (3 passes read like 1, then 0).

**Learned**
- The iron's thermostat switches the heat on and off, so calibrate from a cold start.
- Every pass must go through the clamp in the same direction: wound like a spool, not a figure-8.

**Commit:** `Step 4: CAL=31.6 (+0.5%), 3-pass ratio 2.82 (closes P-07, P-08)` · **Sketch:** [`07_monitor`](../firmware/07_monitor/07_monitor.ino)

![41 A error (P-07)](../media/step-4-calibrate-log/4.5-p07-error-41a.png)
![Before calibration](../media/step-4-calibrate-log/4.5-calibration-before.png)
![After calibration](../media/step-4-calibrate-log/4.5-calibration-after.png)
![Figure-8 loop](../media/step-4-calibrate-log/4.6-loop-figure-eight-photo.jpeg)
![Three-pass check](../media/step-4-calibrate-log/4.6-three-pass-check.png)

All photos: [`media/step-4-calibrate-log`](../media/step-4-calibrate-log)

---

## S08 · Step 5: OLED

**Dates:** 28/11/26 – 28/11/26 · **Groups:** Yellow (display), Purple, Orange

**Goal:** show live amps and watts on the display.

**Predictions**
- I²C address 0x3C.
- The display matches the Serial Monitor.

**Measurements**
- Nothing found at first (P-09), then 0x3C.
- First reading: 0.47 A / 60 W.

**Comparison:** the display matches the Serial Monitor.

**Problem:** P-09 (display wires not plugged back into the ESP32).

**Learned:** check every connection after rewiring, not just the new ones.

**Commit:** `Step 5: OLED shows live amps and watts (closes P-09)` · **Sketches:** [`08_i2c_scan`](../firmware/08_i2c_scan/08_i2c_scan.ino), [`08_monitor_oled`](../firmware/08_monitor_oled/08_monitor_oled.ino)

![Step 5 diagram](../media/step-5-oled/step5-diagram.png)
![First OLED reading](../media/step-5-oled/5.3-oled-first-reading.jpg)

---

## S09 · Step 6: TV log

**Dates:** 28/11/26 – 01/12/26 · **Groups:** Red, Blue, Purple, Grey

**Goal:** 3 days of TV data, compared with the 135 W rating plate.

**Predictions**
- 50–150 W when the TV is on.
- 0 W when it's off (standby is about 1 W, too small to see).

**Measurements**
- Average while on: 108.4 W.
- Hours on per day: 1.80 h.
- kWh per day:

| Day | kWh |
|---|---|
| 28/11/26 | 0.4139 |
| 29/11/26 | 0.1962 |
| 30/11/26 | 0 |
| 01/12/26 | 0 |

**Comparisons**
- 108.4 W measured vs 135 W plate = -19.7%.
- Possible reasons:
  - The plate is a maximum rating.
  - P = I × 127 is apparent power, which is higher than real power for a TV's electronic power supply (power factor below 1).

**Problem:** P-10 (constant 14.5 A whether the TV was on or off: the clamp plug had come out of the jack).

**Learned:** a reading that never changes is a fault, not a measurement.

**Commit:** `Step 6: 3 days of TV data, -19.7% vs rating plate (closes P-10)` · **Sketch:** [`07_monitor`](../firmware/07_monitor/07_monitor.ino) with `TURNS = 3`

![Step 6 diagram](../media/step-6-tv-log/step6-diagram.png)
![TV rating plate](../media/step-6-tv-log/6.1-tv-rating-plate-135w.jpg)
![Setup at the TV](../media/step-6-tv-log/6.2-setup.jpg)

---

## Summary

- **Set out to:** build a clip-on monitor that measures a home appliance's current safely, without opening any outlet or appliance.
- **Built:** ESP32 + SCT-013 clamp, a 1.60 V bias circuit, my own RMS code, Google Sheets logging every 10 s, and an OLED display.
- **Measured:**
  - Calibrated to **+0.5%** against an independent reference (the iron, 9.85 A).
  - 3-pass ratio 2.82.
  - TV: 0.195 kWh/day, -19.7% vs its rating plate.
- **Three things I learned:**
  1. **Check against something independent (P-07).** A 320% error was hidden by a noise value that was too high. Checking the raw wave against the iron showed the hardware was fine and the calibration wasn't.
  2. **Direction matters (P-08).** Current through the clamp adds up only if every pass goes the same way. A figure-8 cancels itself.
  3. **A constant reading is a fault (P-10).** 14.5 A that never changed meant the input wasn't connected, not that the TV used 1,846 W.
