# Bill of materials

Prices in Mexican pesos (MXN), ordered 13 October 2026, received 20 October 2026.

| # | Part | Group | Qty | Where | MXN | Status |
|---|---|---|---|---|---|---|
| 1 | ESP32 DevKit V1, 30-pin, micro-USB (CP2102) | Purple: controller | 1 | uelectronics.com | 146.00 | Used |
| 2 | SCT-013-030 current clamp (30 A / 1 V, internal burden) | Blue: sensing | 1 | uelectronics.com | 128.00 | Used |
| 3 | 3.5 mm jack breakout (female, TRRS), header soldered | Blue: sensing | 1 | uelectronics.com | 11.00 | Used |
| – | UNIT Electronics shipping | – | – | – | 145.00 | – |
| 4 | Kit 3386: breadboard, 1 kΩ, 10 kΩ, 10 µF, jumpers, potentiometer | Grey / Green | 1 | Mercado Libre | 98.00 | Used |
| 5 | U-VOLT micro-USB data cable | Purple: controller | 1 | Mercado Libre | 49.99 | Used |
| 6 | Yixoo XL830L multimeter | Orange: tools | 1 | Mercado Libre | 95.99 | Used |
| 7 | Volteck ED-2B domestic extension cord, 2 m, white (one wire separated for the clamp) | Red: mains | 1 | [Amazon MX](https://a.co/d/08XBVexu) | 58.00 | Used |
| 8 | OLED SSD1306 0.96" I²C | Yellow: display | 1 | Mercado Libre | 87.00 | Used (optional) |
| – | Tekpower M920 line splitter | Red: mains | 1 | Amazon MX | 234.83 | Not used: clamp didn't fit its bar ([P-06](../docs/build-log.md#s04--step-31-33-clamp-hardware)), returned |
| – | Phone charger (USB power for the 3-day log) | Purple: controller | 1 | Already owned | 0 | Used |

**Spent, without the returned splitter:** 760.98 MXN (including shipping) + 58.00 MXN extension cord = **818.98 MXN**.

## Parts inside the circuit

| Part | Value | Where on the breadboard | Job |
|---|---|---|---|
| Resistor | 10 kΩ (measured 9.64 kΩ) | f30 → + rail | Top half of the bias divider |
| Resistor | 10 kΩ | g30 → – rail | Bottom half of the bias divider |
| Capacitor | 10 µF | h30 → – rail (stripe to –) | Steadies the 1.60 V midpoint |
| Resistor | 1 kΩ | j42 → j46 | Limits current into D34 during start-up surges |
| Jack | 3.5 mm breakout | f40–f43 (coil on rows 40 and 42) | Connects the clamp |

## Software (all free)

Arduino IDE 2 · ESP32 board package (esp32 by Espressif) · CP2102 USB driver · EmonLib (with `ADC_BITS` set to 12 in `EmonLib.h`) · Adafruit SSD1306 + Adafruit GFX · Google Sheets + Apps Script · GitHub Desktop
