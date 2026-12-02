# Lab 6: DC Motor Control with PWM and an H-Bridge

📄 [Lab report (PDF)](report.pdf)

A DC motor driven through an **L293D H-bridge**:

- **Speed:** the Pi's hardware PWM output on wPi 26 (BCM 12) goes to the L293D's enable pin.
- **Direction:** two GPIO pins on the L293D inputs (IN1 = wPi 4, IN2 = wPi 5).

| Exercise | Code | What it does |
|---|---|---|
| 1. Direction + speed | [`Lab6EX1.cpp`](src/Lab6EX1.cpp) | Forward at PWM 700/1024 (≈68 %) for 5 s, brake 1 s, reverse 5 s, stop |
| 2. Two-button control | [`Lab6EX2.cpp`](src/Lab6EX2.cpp) | S1 (wPi 0) toggles the motor on and off. S2 (wPi 2) steps the speed 256 → 512 → 768 → 1024 and wraps back. Buttons are read by edge-detected polling with a 250 ms debounce |

H-bridge truth table used:

| IN1 | IN2 | Motor |
|---|---|---|
| HIGH | LOW | forward |
| LOW | HIGH | reverse |
| LOW | LOW | stop |

## Oscilloscope captures (NI ELVIS III, across the motor)

| | |
|---|---|
| ![Exercise 1](images/scope-ex1.png) **Exercise 1** (6.25 MS/s, ±2.5 ms) | ![PWM 256, rotor on](images/scope-pwm256-rotor-on.png) **PWM 256, motor turning on** (100 MS/s, ±25 µs) |
| ![PWM 512, rotor on](images/scope-pwm512-rotor-on.png) **PWM 512, rotor on** (6.25 MS/s) | ![PWM 1024, rotor on](images/scope-pwm1024-rotor-on.png) **PWM 1024, rotor on** (100 MS/s) |

Once the rotor spins, the trace gets much noisier. That is commutator brush noise plus the motor's back-EMF on top of the drive signal, and the inductive ringing after each edge is clear in the 100 MS/s captures.

The control is **open-loop**: there is no speed sensor, so the Pi sets the duty cycle and assumes the motor follows.

## Review notes

**The scope shows pulses about 2.4 µs apart (~400 kHz), not a slow square wave.** WiringPi's `pinMode(pin, PWM_OUTPUT)` puts the PWM peripheral in **balanced mode** by default. Balanced mode spreads the "on" clock ticks evenly across each period instead of sending one long pulse, so there is no single duty-cycle-wide pulse to read off the scope. That is most likely why the captures look this way.

The motor still gets the right average voltage, but the H-bridge switches very fast and the duty cycle is hard to read. **Mark-space mode** gives the classic fixed-frequency rectangle:

```cpp
pinMode(PWM_PIN, PWM_OUTPUT);
pwmSetMode(PWM_MODE_MS);   // one pulse per period, width = value / range
pwmSetRange(1024);
pwmSetClock(4);            // f = PWM base clock / 4 / 1024 (about 4.7 kHz with a 19.2 MHz base clock)
```

The PWM base clock is different on different Pi models, so the frequency should be checked on the scope after the change. I haven't run this on hardware yet; it's the next thing I'd try.
