# ESP32 Home Energy Monitor

A clip-on monitor that measures how much current a home appliance draws, without opening any outlet or appliance. Calibrated to **+0.5%** against a measured reference, it logged a TV for 3 days: **0.195 kWh per day**.

![The monitor installed at the TV](media/step-6-tv-log/6.2-setup.jpg)

## Why I built it

I wanted to test electrical engineering with my own hands before studying it, and I wanted to know what the appliances at home actually cost to run. I set myself one rule: measure real mains current safely, without touching mains wiring.

## Results

| Result | Value |
|---|---|
| Calibration error vs the reference (9.85 A iron) | **+0.5%** (9.90 A measured), down from +320% on the first run |
| Calibration factor | 31.6 (the clamp is rated 30, a 5% difference) |
| 3 passes through the clamp vs 1 | ratio 2.82 (3 expected) |
| Smallest load I can see | about 25 W with 3 passes on laptop USB; 50 W threshold on the phone charger (see below) |
| TV energy per day (3-day average) | 0.195 kWh |
| TV hours on per day | 1.80 h |
| TV power while on vs 135 W rating plate | 108.4 W (-19.7%) |
| Estimated monthly cost of the TV | 5.91 MXN (0.195 kWh/day × 30 × 1.01 MXN/kWh, my CFE bill) |

![TV power over one day](analysis/tv-day.png)
![TV energy per day](analysis/tv-per-day.png)

## How it works

```mermaid
flowchart LR
  A[Mains wire] -->|magnetic field| B[SCT-013 clamp]
  B --> C[Bias circuit<br/>1.60 V midpoint]
  C --> D[ESP32 analog pin D34]
  D --> E[RMS in code]
  E -->|Wi-Fi, every 10 s| F[Google Sheet]
  E --> G[OLED display]
```

The clamp is a transformer: current in the wire induces a small AC voltage in its coil, 1 V at 30 A. The ESP32 can't read negative voltages, so two 10 kΩ resistors hold its input at a midpoint (measured 1.60 V) and the wave swings around it.

![Circuit diagram](hardware/circuit-diagram.png)

The code takes 2,000 samples, subtracts their average (the midpoint), and computes the RMS value:

$$V_{rms} = \sqrt{\frac{1}{N}\sum_{i=1}^{N}(v_i - \bar{v})^2} \qquad I_{rms} = \frac{\text{CAL} \times \sqrt{V_{rms}^2 - V_{noise}^2}}{\text{TURNS}}$$

Subtracting the average removes the bias; squaring and averaging gives the wave's effective size. Power is estimated as P = I × 127 V. Before trusting the maths on real current, I checked my RMS code on a perfect test sine: it returned 707.11 for an amplitude of 1000, exactly 1000 ÷ √2.

## Calibration

I had no power meter, so I made my own reference. A clothes iron is a plain heating element: I measured its resistance across the plug pins (12.9 Ω), giving 127 V ÷ 12.9 Ω = **9.85 A**.

1. **Noise floor:** with nothing plugged in, the input still reads 0.019 V, which looks like about 0.6 A. The code subtracts it.
2. **Calibration factor:** I read the iron only while its heating light was on, then adjusted the factor (new CAL = old CAL × 9.85 ÷ reading). The error went from −18.5% to **+0.5%**.
3. **Small loads:** passing the wire through the clamp 3 times triples the signal. I measured a ratio of 2.82, slightly under 3 because the ESP32 reads low near the top of its input range.

**Limits:** the iron's resistance was measured cold (a hot element has higher resistance), and 127 V is the nominal voltage, not measured. The reference itself is probably accurate to a few percent.

**Noise on the phone charger:** I calibrated with the ESP32 powered from my laptop, where the noise floor was 0.019 V. For the 3-day log it ran from a phone charger, and with the TV off the readings sat at about 15–20 W instead of 0: the charger adds electrical noise. The TV draws about 110 W when on, so in the analysis I count only readings above 50 W as "on". This also stops the noise adding about 0.4 kWh a day to the energy total. I also removed the 2 hours of fault readings from P-10 (Vrms above 1.0) and kept them in the `Test` tab as evidence.

## What went wrong and what I learned

Eleven problems are logged as [Issues](../../issues) and in the [build log](docs/build-log.md). The four that taught me most:

- **The reading was 320% too high (P-07).** 41.5 A from a 9.85 A iron. A noise value set too high (0.198 V) was hiding the real cause. Checking the raw waveform showed the hardware was fine; measuring the noise properly (0.019 V) and calibrating from heating-only readings fixed it. *Lesson: check a result against something independent.*
- **3 passes read the same as 1 (P-08).** I had looped the wire in a figure-8, so current went through the clamp both ways and cancelled. Winding it like a spool fixed it. *Lesson: direction matters.*
- **A constant 14.5 A, TV on or off (P-10).** The clamp's plug had pulled out of its jack, leaving the input unconnected. *Lesson: a reading that never changes is a fault, not a measurement.*
- **The TV vs its label.** I measured about 108 W while it was on, 20% below the 135 W on its rating plate. My P = I × 127 is apparent power, and a TV's electronic power supply draws current in pulses (power factor below 1), so some of that gap is expected: real power is lower than apparent power.

## Bill of materials

About **819 MXN** in total (818.98 MXN, including shipping). Full list with prices: [`hardware/bill-of-materials.md`](hardware/bill-of-materials.md).

## Safety

- I never opened an outlet, a plug or an appliance.
- The clamp goes around one separated wire of an intact extension cord. It only senses the magnetic field and makes no electrical contact.
- Nothing on the breadboard connects to the wall; the electronics run on 3.3 V from USB.
- A 1 kΩ resistor protects the ESP32's input from start-up surges.
- The iron was always standing on its heel, watched, and unplugged after each test.

## How to reproduce

1. Install **Arduino IDE 2**, the **esp32 by Espressif** board package and the **CP2102** USB driver.
2. Install the libraries **EmonLib** (open `EmonLib.h` and change `ADC_BITS` from 10 to 12), **Adafruit SSD1306** and **Adafruit GFX**.
3. Build the circuit in [`hardware/`](hardware/), following the diagrams in [`docs/build-log.md`](docs/build-log.md).
4. Make a Google Sheet with a tab named `log` (headers: Timestamp, Irms_A, Power_W, Vrms). In **Extensions → Apps Script** paste:
   ```javascript
   function doGet(e) {
     const sheet = SpreadsheetApp.getActiveSpreadsheet().getSheetByName('log');
     sheet.appendRow([new Date(), Number(e.parameter.irms), Number(e.parameter.watts), Number(e.parameter.vrms)]);
     return ContentService.createTextOutput('OK');
   }
   ```
   Deploy it as a **Web app** (execute as Me, access Anyone) and copy its link.
5. In `firmware/07_monitor/`, copy `secrets.example.h` to `secrets.h` and fill in your Wi-Fi name, password and the web app link. `secrets.h` is in `.gitignore`.
6. Select board **DOIT ESP32 DEVKIT V1**, upload `07_monitor` (or `08_monitor_oled` with the display), and open the Serial Monitor at 115200 baud.
7. Calibrate with your own reference load: set `NOISE_VRMS` from an unplugged reading, then adjust `CAL`.

The `firmware/` folder has every step in order, from `01_blink` to `08_monitor_oled`.

## Next steps

- **Measure voltage too**, with a 9 V AC adapter, to get real power and power factor instead of estimating P = I × 127.
- **An enclosure**, so the breadboard can stay installed safely.
- **More appliances:** the fridge's compressor cycles would be the next test.

## About

Built by **Diego Hurtado** in Chihuahua, Mexico, October–November 2026. MIT licence. [LinkedIn](https://www.linkedin.com/in/diego-hurtado-90354428b/)
