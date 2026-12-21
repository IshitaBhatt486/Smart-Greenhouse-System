<p align="center">
  <picture>
    <source srcset="media/greenhouse-banner.webp" type="image/webp">
    <img src="media/greenhouse-banner.gif" alt="Hand-drawn animation: a plant wilts in a sun-baked greenhouse until the STM32 controller clicks the fan on, the temperature drops and the plant perks up and blooms" width="800">
  </picture>
</p>

# Smart Greenhouse System

Firmware for an **STM32F303RE** smart greenhouse monitor and controller, configured with STM32CubeMX/CubeIDE.

## Features

- Reads **air quality** (MQ-135), **temperature/humidity** (DHT22), and **light** (LDR).
- Raises an alert output for air quality, temperature and light, with a margin so it does not flicker near the threshold.
- Checks every reading, ignores single spikes, and raises the temperature alert if the sensor stops answering.
- Can be tested on a PC, without the board.
- Cycles live readings on a 16x2 LCD and writes diagnostics to UART2 at 115200 baud.

Thresholds are defined near the top of [`ProjectFiles/main.c`](ProjectFiles/main.c): air quality, 29 C temperature, and light level 1200.

## Hardware

<img src="media/schematic.png" alt="System schematic" width="760">

<img src="media/pinout.png" alt="STM32 pinout" width="760">

## Tested without the board

The real `main.c` is compiled for a PC and connected to a [simulated board](tests/fake_board): a DHT22 that answers bit by bit with the datasheet's timing, two analog sensors and three outputs.

![Share of readings ignored and number of alert switches, original against current firmware](media/firmware-test.png)

| | Original | Current |
|---|---:|---:|
| Valid readings ignored by the temperature alert, over 20,560 real room readings | 65% | **0%** |
| Temperature alert switches in a simulated week (ideal: 14) | 580 | **18** |
| Temperature alert precision / recall | 99.1% / 99.7% | 92.5% / **100%** |
| Alert when the sensor is unplugged | never | **after 11 s** |

**Lesson:** the DHT22 sends only the last byte of its checksum. The original compared it with the full sum, so most good readings were thrown away. The margin costs some precision, because an alert stays on a little longer, and in return the outputs stop switching hundreds of times.

The real readings come from a [UCI dataset](tests/data/README.md) of an indoor room. The week in a greenhouse is a simple heat model with sun, clouds, noise and faults, so it tests the logic and not the plants. Timing and wiring still need the real board.

```bash
make -C tests test firmware      # Linux, macOS or WSL, with gcc
python3 tests/simulate.py
```

## Control flow & configuration

<img src="media/flowchart.png" alt="Firmware flowchart" width="760">

<img src="media/clocktree.png" alt="STM32 clock tree" width="760">

<img src="media/consumption-profile-by-step.png" alt="Power-consumption profile" width="760">

- MCU configuration: `ProjectFiles/SmartGreenhouseSystem.ioc` 
- Application code: `ProjectFiles/main.c`
- Decisions (decoding, filter, alerts): `ProjectFiles/greenhouse.c`; add it to the CubeIDE project beside `main.c`
- 16x2 LCD driver: `ProjectFiles/ECUAL/LCD16X2/`

## Problems solved

| What went wrong | How it was found | Fix | Effect |
|---|---|---|---|
| 65% of good readings were thrown away: the checksum was compared with the full sum instead of its last 8 bits | 20,560 real readings replayed through the real `main.c` on a PC | Compare the last 8 bits, as the [DHT22 datasheet](https://cdn.sparkfun.com/assets/f/7/d/9/c/DHT22.pdf) says | 65% → **0%** ignored |
| The temperature alert switched on and off all the time near its limit | A simulated week with noise | Median of five readings, and a second, lower limit to switch off (as in a Schmitt trigger) | 580 → **18** switches a week, where 14 is ideal |
| The margin keeps an alert on a little too long | Comparing with the true temperature | Accepted: for plants, a late all-clear is better than a missed alert | Precision 99.1 → 92.5%, recall 99.7 → **100%** |

The formulas are explained in [the maths](docs/math.md). The full report is available as [LaTeX source](reports/latex/README.md).
