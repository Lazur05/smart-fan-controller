# Smart Fan Controller

[![CI](https://github.com/Lazur05/smart-fan-controller/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Lazur05/smart-fan-controller/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/tag/Lazur05/smart-fan-controller?label=release)](https://github.com/Lazur05/smart-fan-controller/tags)
[![License: MIT](https://img.shields.io/github/license/Lazur05/smart-fan-controller)](LICENSE)
![PlatformIO](https://img.shields.io/badge/PlatformIO-build-orange?logo=platformio&logoColor=white)
![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
[![Wokwi](https://img.shields.io/badge/Wokwi-try_online-8A2BE2)](https://wokwi.com/projects/484037462188547073)

**English** | [Polski](README.pl.md)

A temperature-controlled fan for Arduino Uno. A DHT11 sensor measures the temperature, a potentiometer sets the target, and a DC fan driven through an L293D speeds up as the room gets warmer. An RGB LED and a buzzer report the system state, and an IR remote switches between automatic and manual mode and acknowledges alarms.

The project is built with PlatformIO, split into modules, covered by unit tests that run on a PC, checked by GitHub Actions on every push, and can be run in the Wokwi simulator without any hardware.

![Smart Fan Controller in action](docs/images/hero.gif)

---

## Table of contents

- [Features](#features)
- [Try it online](#try-it-online)
- [Hardware](#hardware)
- [Wiring](#wiring)
- [Remote control](#remote-control)
- [How it works](#how-it-works)
- [Software architecture](#software-architecture)
- [Build and upload](#build-and-upload)
- [Tests and CI](#tests-and-ci)
- [Configuration](#configuration)
- [Troubleshooting](#troubleshooting)
- [Known limitations](#known-limitations)
- [Roadmap](#roadmap)
- [Version history](#version-history)
- [License](#license)

---

## Features

- **Proportional fan control.** Speed rises linearly with how far the temperature is above the setpoint, from the motor's minimum start PWM up to 100% at +5 °C.
- **Hysteresis.** The fan turns on at setpoint + 1 °C and off at the setpoint, so it does not click on and off when the reading hovers around the threshold.
- **Fail-safe.** After 3 failed sensor readings in a row the temperature is treated as unknown and the fan runs at full speed.
- **State machine with priorities:** `FAULT > ALARM > WARN > OK`, shown with an RGB LED.
- **Non-blocking alarm buzzer** with different patterns for `ALARM` and `FAULT`. There is no `delay()` anywhere in the program.
- **IR remote:** AUTO / MANUAL modes with bumpless transfer, manual speed steps, and alarm acknowledge.
- **16×2 I2C LCD** with temperature, humidity, setpoint or mode, fan speed, and a custom bell icon for an acknowledged alarm.
- **Unit tests** for all control logic (22 tests, Unity, run on a PC).
- **CI** on GitHub Actions: tests, firmware build for the board and for the simulator.
- **Wokwi simulation** from the same source code, switched by a build flag.

---

## Try it online

[![Wokwi simulation](docs/images/wokwi.png)](https://wokwi.com/projects/484037462188547073)

**[▶ Open the simulation on Wokwi](https://wokwi.com/projects/484037462188547073)**

Use the DHT22 sliders to change temperature and humidity, the potentiometer to change the setpoint, and the virtual remote to switch modes.

The simulation differs from the real circuit in a few places:

| Real circuit | Wokwi | Why |
|---|---|---|
| DHT11 | DHT22 | Wokwi only has a DHT22 part |
| L293D + DC fan | LED on D9 (brightness = PWM duty) | Wokwi has no L293D or DC motor part |
| LAFVIN remote codes | Wokwi remote codes | Different remotes send different NEC commands |

All differences are handled in `include/config.h` with the `SIMULATION` build flag. The control logic is exactly the same.

> The online project is a copy of the code that matches release **v1.0**. To simulate the current code, build the `wokwi` environment and run it with the [Wokwi extension for VS Code](https://docs.wokwi.com/vscode/getting-started) (see [Build and upload](#build-and-upload)).

---

## Hardware

| Part | Qty | Notes |
|---|---|---|
| Arduino Uno R3 | 1 | |
| LCD 1602 with I2C backpack (PCF8574) | 1 | address `0x27` |
| DHT11 temperature and humidity module | 1 | 3-pin module with a pull-up resistor |
| Potentiometer 10 kΩ | 1 | setpoint |
| L293D motor driver | 1 | channel 1 used, channel 2 disabled |
| Small DC motor with fan blade | 1 | |
| MB102 breadboard power supply + 9 V adapter | 1 | motor power, see [Known limitations](#known-limitations) |
| RGB LED, common cathode | 1 | + 3 × 220 Ω resistors |
| Active buzzer | 1 | |
| IR receiver module + NEC remote | 1 | LAFVIN kit |
| Electrolytic capacitor 1000 µF | 1 | on the motor supply rail |
| Breadboard and jumper wires | | |

---

## Wiring

### Pin map

| Component | Arduino pin | Notes |
|---|---|---|
| LCD SDA / SCL | A4 / A5 | hardware I2C |
| DHT11 DATA | D2 | |
| Potentiometer wiper | A0 | outer pins to 5 V and GND |
| L293D EN1 (pin 1) | D9 | PWM, Timer1 |
| L293D IN1 (pin 2) | D8 | |
| L293D IN2 (pin 7) | D7 | |
| RGB LED R / G / B | D5 / D6 / D10 | each through 220 Ω |
| Active buzzer | D4 | |
| IR receiver OUT | D12 | |

The IRremote library uses **Timer2** on the Uno, which also drives PWM on D3 and D11. That is why the fan and the LED use D5, D6, D9 and D10.

### L293D

| L293D pin | Connected to |
|---|---|
| 1 (EN1) | D9 |
| 2 (IN1) | D8 |
| 3 (OUT1) | motor wire 1 |
| 4, 5, 12, 13 (GND) | motor-side GND rail |
| 6 (OUT2) | motor wire 2 |
| 7 (IN2) | D7 |
| 8 (VCC2, motor supply) | motor-side +5 V rail (MB102) |
| 9 (EN2) | GND (channel 2 disabled) |
| 16 (VCC1, logic supply) | Arduino 5 V |

### Power

The breadboard is split into two power domains:

```
Arduino 5V ──► logic rail ──► LCD, DHT11, potentiometer, RGB LED, buzzer, IR receiver, L293D VCC1
MB102 5V   ──► motor rail ──► L293D VCC2 (+ 1000 µF capacitor)

GND: Arduino GND ── logic rail GND ── one jumper ── motor rail GND
```

- The `+` rails of the two sides are **never** connected. Only the grounds are shared.
- All L293D ground pins go to the **motor-side** ground, so the motor current does not flow through the logic ground.
- The MB102 jumper on the logic side is removed (or set to OFF).

---

## Remote control

| Key (LAFVIN) | Key (Wokwi) | AUTO | MANUAL |
|---|---|---|---|
| **OK** | Play | switch to MANUAL, keep current speed | switch back to AUTO |
| **▲** | + | — | faster (from 0 jumps straight to the minimum start speed) |
| **▼** | − | — | slower (below the minimum goes straight to 0) |
| **0** | 0 | — | stop |
| **\*** | C | acknowledge alarm | acknowledge alarm |

Holding ▲ or ▼ repeats the step. Holding OK or \* only counts as one press.

---

## How it works

### Display

```
T:24.5°C H: 45%🔔      ← temperature | humidity | alarm acknowledged
Set: 26°C F: 69%       ← setpoint (or "MANUAL") | fan speed (PWM duty)
```

### Fan control (AUTO)

1. The potentiometer sets the target temperature: **20–35 °C** in 1 °C steps. The reading is averaged over 8 samples to remove ADC noise.
2. If the fan is off, it starts when the temperature reaches **setpoint + 1 °C**. If it is running, it stops at **the setpoint**. In between it keeps its current state (hysteresis).
3. While running, the speed rises linearly from the minimum start PWM (**150**, measured on this motor) at a small excess, up to **255** at **+5 °C** and above.

The small DC motor does not start below PWM ≈ 135 and stops at ≈ 75–80. The minimum of 150 leaves a safety margin so the fan always starts.

### System states

```mermaid
flowchart TD
    R["New temperature reading"] --> N{"Temperature unknown?<br/>(3 failed readings in a row)"}
    N -- yes --> F["FAULT<br/>purple LED, fan 100%<br/>short beep every 3 s"]
    N -- no --> A{"Temperature ≥ setpoint + 5 °C?"}
    A -- yes --> AL["ALARM<br/>red LED<br/>beep 200 ms every 1 s"]
    A -- no --> W{"Fan running?"}
    W -- yes --> WA["WARN<br/>yellow LED"]
    W -- no --> O["OK<br/>green LED"]
```

The order of the checks is the priority. A sensor fault always wins, even if the last known temperature was very high.

On power-up the temperature is not known yet, so the system starts in `FAULT` for about 2 seconds: purple LED, one beep and the fan at 100%. This works as a self-test of the LED, buzzer and fan before the first reading arrives.

### Modes

```mermaid
stateDiagram-v2
    [*] --> AUTO
    AUTO --> MANUAL: OK (keeps current speed)
    MANUAL --> AUTO: OK
```

- The controller always starts in **AUTO**, so after a power loss it does not come back running at a forgotten manual speed.
- **Bumpless transfer:** switching to MANUAL takes over the current fan speed, so the fan does not suddenly stop or jump.
- In MANUAL the LED and the buzzer still work. The operator controls the fan, but the system keeps warning.

### Alarm acknowledge

Pressing \* silences the **current** alarm. Any state change re-arms the buzzer, so a new alarm (or a sensor fault later on) is always heard. The LED stays red while the problem lasts. This follows the alarm acknowledge pattern used in industrial HMIs, instead of a mute switch that is easy to forget.

### Non-blocking timing

There is no `delay()` in the program. Every task (sensor every 2 s, potentiometer every 180 ms, buzzer pattern) checks the time with `millis()` and returns immediately, so the remote, the display and the fan always react without lag. The buzzer pattern is calculated from how long the current state has lasted:

```cpp
(now - stateChangedAt) % period < onTime
```

### PWM signal

Captured with the Wokwi logic analyzer on D9 and viewed in PulseView. The period is about 2 ms (≈ 490 Hz) and only the duty cycle changes:

| 59% (PWM 150): high ≈ 1.2 ms | 89%: high ≈ 1.8 ms |
|---|---|
| ![PWM 59%](docs/images/pwm-59.png) | ![PWM 89%](docs/images/pwm-89.png) |

---

## Software architecture

```
smart-fan-controller/
├── include/
│   └── config.h            # pins, LCD, timing, IR codes, SIMULATION switches
├── lib/control/            # pure logic, no Arduino dependency
│   ├── control.h
│   └── control.cpp
├── src/
│   ├── main.cpp            # state, setup(), loop(), wiring the modules together
│   ├── fan.h / .cpp        # L293D driver
│   ├── status_led.h / .cpp # RGB LED
│   ├── buzzer.h / .cpp     # buzzer
│   ├── display.h / .cpp    # LCD (the lcd object is private to this module)
│   └── ir_remote.h / .cpp  # IR receiver, key mapping, repeat filtering
├── test/test_control/      # unit tests (Unity)
├── .github/workflows/ci.yml
├── diagram.json            # Wokwi circuit
├── wokwi.toml
└── platformio.ini
```

Design rules used in the project:

- **Logic is separated from hardware.** `lib/control` contains pure functions (`calculateFanPwm`, `determineState`, `isBuzzerOn`, `stepManualPwm`, `pwmToPercent`, `stateName`). They only include `<stdint.h>` and `<math.h>`, so they compile and run on a PC, which is what makes the unit tests possible.
- **Hardware modules only do what they are told.** `fan`, `status_led`, `buzzer` and `display` hide pins and libraries behind small APIs (`fanSetPwm()`, `ledShowState()`, `buzzerSet()`, `displayTemperature()` …). Decisions are made in `main.cpp`.
- **One source of truth.** The fan is controlled only in `updateFan()`, and the state is changed only in `updateStatus()`.
- **One time measurement per loop.** `millis()` is read once at the start of `loop()` and passed to the functions that need it.

---

## Build and upload

### Requirements

- [VS Code](https://code.visualstudio.com/) with the [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) extension
- For local unit tests: a C++ compiler (`g++`). On Windows, for example [MSYS2](https://www.msys2.org/) with the `mingw-w64-ucrt-x86_64-gcc` package added to `PATH`.
- Optional: [Wokwi for VS Code](https://docs.wokwi.com/vscode/getting-started)

### Environments

| Environment | Purpose |
|---|---|
| `uno` (default) | firmware for the real board |
| `native` | unit tests on a PC |
| `wokwi` | firmware for the simulator (`uno` + `-DSIMULATION`) |

### Commands

```bash
git clone https://github.com/Lazur05/smart-fan-controller.git
cd smart-fan-controller

pio run -e uno                 # build
pio run -e uno -t upload       # build and upload to the board
pio device monitor             # serial monitor (115200 baud)

pio test -e native             # unit tests

pio run -e wokwi               # build for the simulator,
                               # then in VS Code: "Wokwi: Start Simulator"
```

On Windows, run these commands in the PlatformIO terminal (`PlatformIO: New Terminal`), or use the PlatformIO sidebar.

Libraries (installed automatically from `platformio.ini`): LiquidCrystal_I2C, DHT sensor library, Adafruit Unified Sensor, IRremote 5.x.

---

## Tests and CI

The unit tests in `test/test_control` cover all the control logic, with a focus on boundaries, where bugs usually hide:

- fail-safe on an unknown temperature,
- both hysteresis thresholds, with the fan running and stopped,
- minimum and maximum speed, including no `uint8_t` overflow,
- state priorities (`FAULT` beats everything),
- buzzer patterns at the exact on/off boundaries and the start of the next cycle,
- manual speed steps (from 0 to minimum, from minimum to 0, no wrap-around),
- PWM-to-percent conversion.

```
22 Tests 0 Failures 0 Ignored
OK
```

GitHub Actions runs on every push and pull request to `main`:

1. unit tests (`pio test -e native`),
2. firmware build for the board (`pio run -e uno`), with `firmware.hex` saved as a build artifact,
3. firmware build for the simulator (`pio run -e wokwi`), so both branches of the `SIMULATION` switches always compile.

---

## Configuration

Hardware settings are in `include/config.h`, control parameters in `lib/control/control.h`.

| Constant | Value | Meaning |
|---|---|---|
| `SETPOINT_MIN_C` / `SETPOINT_MAX_C` | 20 / 35 | setpoint range (°C) |
| `FAN_HYSTERESIS_C` | 1.0 | fan starts at setpoint + this value |
| `FAN_FULL_SPEED_DELTA_C` | 5.0 | excess temperature for 100% speed |
| `FAN_PWM_MIN` | 150 | lowest PWM at which the motor reliably starts |
| `FAN_MANUAL_STEP` | 26 | manual step (≈ 10%) |
| `ALARM_DELTA_C` | 5.0 | alarm threshold above the setpoint |
| `TEMP_MAX_ERRORS` | 3 | failed readings before `FAULT` |
| `DHT_INTERVAL_MS` | 2000 | sensor read interval |
| `POT_INTERVAL_MS` | 180 | potentiometer read interval |
| `RGB_COMMON_ANODE` | false | set to `true` for a common-anode LED |
| `IR_CMD_*` | | remote codes, read them with the IRremote example sketch for a different remote |

---

## Troubleshooting

Real problems found while building this project.

| Symptom | Cause | Fix |
|---|---|---|
| DHT11 shows 333 °C / 3724 % | wrong `DHT_TYPE` | set `DHT11` (or `DHT22`) to match the sensor |
| Sensor is read many times per second | interval stored as `uint8_t` (2000 wraps to 208) | always store times as `uint32_t` |
| Arduino resets, laptop "disconnects" USB | 5 V shorted to GND (two wires in the same breadboard column) | one column = one signal |
| Potentiometer gives random values | the flat lugs of a panel potentiometer barely touch the breadboard | connect it with female jumper wires |
| LCD is dim when powered from MB102 | logic powered from the motor supply | power the logic from the Arduino 5 V pin |
| MB102 LED glows with USB only | L293D inserted the wrong way round | notch must point to pin 1 |
| MB102 LED glows faintly (~3.8 V on the motor rail) with USB only, correct wiring | leakage from IN1 through the L293D output stage into the unpowered VCC2 | set IN1 LOW when PWM is 0 (done in `fanSetPwm()`) |
| LCD dims more as the fan speeds up; Arduino 5 V drops to 4.5 V | motor current (~700 mA) flowing through the Arduino supply after a wiring mistake | rebuild the L293D section and check it with a continuity tester |
| Fan slows down at 100%, IR receiver stops working, MB102 regulator is too hot to touch | the linear AMS1117 regulator turns (9.3 − 5) V × ~0.5 A ≈ 2 W into heat and hits thermal limiting; motor rail drops below 4 V | power the motor from 5 V directly (buck converter or USB 5 V), not through a linear regulator |
| `no instance of overloaded function IRrecv::begin` | IRremote 5.0 removed `begin(pin, bool)` | use `IrReceiver.begin(pin)` |
| `multiple definition of ...` at link time | a variable defined in a header included by two `.cpp` files | keep only declarations in headers |
| Build for `uno` fails, build for `wokwi` passes | `#define DHT_TYPE DHT11;` – the semicolon becomes part of the macro | no semicolon after `#define`; build every environment in CI |
| `pio` is not recognised in the terminal (Windows) | PlatformIO is not in `PATH` | use the PlatformIO terminal |

---

## Known limitations

- **Motor power.** With a 9 V adapter, the linear regulator on the MB102 overheats when the fan runs at 100% for a long time. The planned fix is a buck converter set to 5 V for the motor (see [Roadmap](#roadmap)).
- **IR during sensor reads.** The DHT library disables interrupts for a few milliseconds every 2 seconds, so a single remote press can occasionally be missed. Pressing again works.
- **DHT11 accuracy** is about ±2 °C, which is why the hysteresis is 1 °C and not smaller.
- **L293D losses.** The driver drops about 1.5–2.5 V and gets warm, so the motor never gets the full 5 V.

---

## Roadmap

- [ ] Buck converter (LM2596) for the motor supply
- [ ] 100 nF ceramic capacitor on the motor terminals, RC filter on the IR receiver supply
- [ ] Alarm hysteresis (deadband), so the state does not flicker between `ALARM` and `WARN` at the threshold
- [ ] Motor kick-start: full power for ~200 ms on start, then a lower minimum speed
- [ ] Replace the L293D with a MOSFET driver (e.g. TB6612FNG) for lower losses
- [ ] Automated simulation tests with Wokwi CI

---

## Version history

| Version | Changes |
|---|---|
| `v0.1` | LCD, DHT11, setpoint from the potentiometer |
| `v0.2` | fan control through the L293D with PWM, sensor fail-safe |
| `v0.3` | hysteresis, RGB status LED, buzzer, state machine |
| `v1.0` | modules, unit tests, CI, IR remote (AUTO/MANUAL, alarm acknowledge), Wokwi simulation |

---

## License

[MIT](LICENSE)
