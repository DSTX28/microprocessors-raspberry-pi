# Lab 2: GPIO Programming with WiringPi (C++)

📄 [Lab report (PDF)](report.pdf)

| Exercise | Code | What it does |
|---|---|---|
| 1. Two LEDs | [`Lab2EX1.cpp`](src/Lab2EX1.cpp) | `wiringPiSetup()`, `pinMode(OUTPUT)` and `digitalWrite(HIGH)` on wPi 1 (GPIO 18) and wPi 4 (GPIO 23) |
| 2. 4-bit binary counter | [`Lab2EX2.cpp`](src/Lab2EX2.cpp) | Counts 0–15 once per second. Bit masks `count & 0x01 … 0x08` drive four LEDs (GPIO 18 = LSB … GPIO 25 = MSB); the code treats the LEDs as active-low (LOW = on) |
| 3. Button toggles LED | [`Lab2EX3.cpp`](src/Lab2EX3.cpp) | Polls the button every 50 ms, toggles the LED on each HIGH→LOW edge (not on the level), with a 50 ms delay as the debounce |

Build: `g++ -std=c++11 -o Lab2_1 src/Lab2EX1.cpp -lwiringPi`

## Measurements (Exercise 1)

| Point | Value |
|---|---|
| GPIO 18 / GPIO 23 output | 3.3 V |
| Across 330 Ω resistor | 2.0 V |
| Across LED | 1.3 V |
| LED current, I = 2.0 V / 330 Ω | **6 mA** |

The resistor and LED drops add up to the 3.3 V pin voltage. At 6 mA each pin is well under the Pi's ~16 mA per-pin guideline. Loads that need more current, or many LEDs together, should be switched through a transistor, with the GPIO pin only driving its base or gate.
