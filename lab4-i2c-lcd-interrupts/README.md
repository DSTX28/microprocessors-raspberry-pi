# Lab 4: I²C LCD, Polling vs Interrupts

📄 [Lab report (PDF)](report.pdf)

A 16×2 HD44780 character LCD, driven over I²C through a PCF8574 8-bit I/O expander (address **0x3F**, found with `i2cdetect -y 1`), with a push button read first by polling and then by interrupt.

<p align="center"><img src="images/lcd-hello-world.jpg" width="520" alt="LCD showing Hello world! and Dax & Daniel"></p>

| Exercise | Code | What it does |
|---|---|---|
| 1. Hello world | [`Lab4EX1.cpp`](src/Lab4EX1.cpp) | LCD init sequence and positioned text |
| 2. Polling | [`Lab4EX2.cpp`](src/Lab4EX2.cpp) | Reads the button every 200 ms and redraws PRESSED / NOT PRESSED |
| 3. Interrupt | [`Lab4EX3.cpp`](src/Lab4EX3.cpp) | `wiringPiISR(BUTTON, INT_EDGE_BOTH, …)`. The callback only records the pin state and sets a flag; the main loop does the slow LCD write |
| 4. Count presses | [`Lab4EX4.cpp`](src/Lab4EX4.cpp) | Counts rising edges in the ISR and shows `Times: N` |
| 5. Debounce (bonus) | [`Lab4EX5.cpp`](src/Lab4EX5.cpp) | Ignores edges less than 150 ms after the last one (`millis()`), so one press counts once |

## How the LCD protocol works

The PCF8574 output byte is mapped to the LCD pins like this:

| P7–P4 | P3 | P2 | P1 | P0 |
|---|---|---|---|---|
| D7–D4 | backlight | EN | RW | RS |

The LCD runs in **4-bit mode**, so every command or character goes out as two nibbles, high nibble first.

For each nibble the code makes **two I²C writes**: one with EN = 1, then one with EN = 0. The LCD latches the data on that falling edge of EN.

- **Init:** `0x33`, `0x32` (drop from 8-bit into 4-bit mode), `0x28` (4-bit, 2 lines, 5×8 font), `0x0C` (display on, cursor off), `0x01` (clear).
- **Cursor position:** `0x80 + 0x40·row + col`, since row 2 starts at DDRAM address 0x40.

## Polling vs interrupts

**Polling (Exercise 2)** wakes up every 200 ms whether or not anything changed. It also clears and rewrites the whole screen every time, which makes the LCD flicker.

**Interrupts (Exercises 3–5)** only wake the main loop when the pin changes. The callback runs on a separate WiringPi thread, so it stays short: read the pin, bump a counter, set a flag.

**Debouncing:** Without it, the count went up by more than one per press. With the 150 ms window, each press counted once.

## Review notes

- **The Exercise 3 display was inverted.** On our board the pin reads **HIGH when the button is pressed**. The report photos show it: in Exercise 2 the LCD reads "PRESSED · Button = HIGH" with a finger on the switch, and in Exercise 3 it reads "PRESSED · Button = LOW" with the switch released. Exercise 3 tested for LOW, so its labels were swapped; it now tests HIGH, like Exercises 2, 4 and 5.
- **The pull resistor setting was backwards.** All four programs enabled the internal **pull-up** (from the handout template). Since a press drives the pin HIGH, the circuit already pulls it low when released, so the internal pull-up was fighting that. They now use `PUD_DOWN`, as Lab 5 does.
- **Shared variables are now `volatile`.** The variables the ISR writes and the main loop reads (`changed`, `button_state`) are now marked `volatile`. Without it, the compiler can keep them in a register and the main loop may never see the update.
- **Smaller fixes:** the address comments said 0x27 while the code (correctly) used 0x3F, so I fixed the comments. `sprintf` became `snprintf` for the 17-byte line buffer.
