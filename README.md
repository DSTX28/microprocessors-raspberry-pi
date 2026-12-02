# Microprocessors: Raspberry Pi Embedded Systems Labs

[![build](https://github.com/DSTX28/microprocessors-raspberry-pi/actions/workflows/build.yml/badge.svg)](https://github.com/DSTX28/microprocessors-raspberry-pi/actions/workflows/build.yml)

Lab work from **ECEN 3213 – Computer-Based Systems in Engineering** (microprocessors): six labs on a Raspberry Pi that run from ARM assembly up to interrupt-driven I²C peripherals and PWM motor control. Each folder has the source code, the lab report I wrote (PDF), photos or oscilloscope captures, and a short write-up.

Built with lab partner **Dax Price**. Reports written by me.

<p align="center"><img src="lab4-i2c-lcd-interrupts/images/lcd-hello-world.jpg" width="560" alt="Raspberry Pi driving a 1602 LCD over I2C, showing Hello world! / Dax & Daniel"></p>

## Labs

| # | Lab | What it covers | Key result |
|---|-----|----------------|------------|
| 1 | [ARM assembly & GPIO](lab1-arm-assembly-and-gpio) | Linux on the Pi, SSH, ARM assembly in GDB, C++ → `.i` → `.s` → `.o` → executable, sysfs GPIO from Bash | `30 + 40` in registers → R3 = 70; 5 Hz LED blink checked on the scope |
| 2 | [GPIO with WiringPi](lab2-gpio-wiringpi) | Digital output, 4-bit binary counter, edge-detected button toggle with debounce | 6 mA LED current (2.0 V measured across 330 Ω), within the GPIO pin limit |
| 3 | [ADC / DAC over I²C](lab3-adc-dac-i2c) | ADS1015 12-bit ADC (single-ended and differential), 4-bit R-2R ladder DAC, LM358 buffer | ADC read the pot correctly; DAC output did **not** track the code ([analysis](lab3-adc-dac-i2c#what-went-wrong-with-the-dac)) |
| 4 | [I²C LCD, polling vs interrupts](lab4-i2c-lcd-interrupts) | HD44780 1602 LCD in 4-bit mode through a PCF8574 expander, `wiringPiISR`, press counting, software debounce | Interrupt-driven display; debounce turned several counts per press into one |
| 5 | [Interrupt-driven stopwatch](lab5-interrupt-stopwatch) | `std::chrono` timing, a three-state machine, two-button lap recording and review, 4 s long-press reset | `MM:SS:mmm` stopwatch with lap history on a 16×2 LCD |
| 6 | [DC motor PWM control](lab6-dc-motor-pwm) | L293D H-bridge, hardware PWM, direction control, two-button speed stepping | Forward/reverse and 4 speed levels; PWM captured on the scope |

## Skills shown

- **Embedded C/C++ on Linux:** GPIO, I²C, hardware PWM and edge-triggered interrupts through WiringPi
- **ARM assembly:** registers, the AAPCS calling convention, calling libc from assembly, stepping through code in GDB
- **Peripherals and datasheets:** ADS1015 configuration registers and byte order, HD44780 command set and 4-bit nibble protocol, L293D H-bridge truth table
- **Concurrency basics:** keeping interrupt callbacks short, using flags shared between the callback and the main loop, debouncing switches
- **Bench measurement:** NI ELVIS III oscilloscope and DMM, Ohm's-law checks, comparing a DAC against its ideal transfer curve

## Hardware

Raspberry Pi (Raspberry Pi OS, `armhf`), breadboard and push buttons, LEDs with 330 Ω resistors, ADS1015 ADC breakout, R-2R resistor ladder, LM358 op-amp, 1602 LCD with PCF8574 I²C backpack (address 0x3F), L293D motor driver with a DC motor, NI ELVIS III.

## Building

On the Pi (needs [WiringPi](https://github.com/WiringPi/WiringPi)):

```bash
g++ -std=c++14 -o Lab5EX4 lab5-interrupt-stopwatch/src/Lab5EX4.cpp -lwiringPi
sudo ./Lab5EX4
```

Each source file's header has its own build line.

**CI** ([`.github/workflows/build.yml`](.github/workflows/build.yml)) runs on every push:

- It compiles every lab against small [stub WiringPi headers](ci/stubs), so the code is checked without a Pi.
- It unit-tests the stopwatch time-formatting helpers ([`tests/test_lab_util.cpp`](tests/test_lab_util.cpp)).
- It cross-compiles Lab 1 for 32-bit ARM and runs it under QEMU to confirm the program prints `70`.

## Reviewing my own code

When I put this repo together I re-read every lab against the datasheets and my own report photos. Each lab README has a **Review notes** section. The main findings:

- **Lab 1:** The assembly program ended with a raw `exit` system call. That skips the C library's buffer flush, so the output disappears when piped (`./Lab1EX3_1 | cat` prints nothing). I fixed it, and CI runs both versions to show the difference.
- **Lab 3:** `wiringPiI2CWriteReg16()` sends the low byte first, but the ADS1015 expects the high byte first. Exercise 1 accounts for this. In Exercises 2–3 the configuration as written decodes to a different input mode than the comments describe. I flagged this for a hardware check rather than changing code that was demonstrated working.
- **Lab 4:** In Exercise 3, the report photos show the LCD reading "PRESSED" while nobody is touching the button. The pin reads HIGH when pressed on our board, so I corrected the test and the pull resistor setting to match.

Code changed after submission is marked `Revision:` in a comment. Everything else is as demonstrated in the lab.
