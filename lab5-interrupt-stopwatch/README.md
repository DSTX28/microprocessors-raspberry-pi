# Lab 5: Interrupt-Driven Stopwatch

📄 [Lab report (PDF)](report.pdf)

A stopwatch built in four steps, from console timing to a two-button lap timer on the I²C LCD.

| Exercise | Code | What it does |
|---|---|---|
| 1. `chrono` timer | [`Lab5EX1.cpp`](src/Lab5EX1.cpp) | Prints `1st place: 00:01:000`, `2nd place: …` once a second for 30 s using `high_resolution_clock` |
| 2. Button stopwatch | [`Lab5EX2.cpp`](src/Lab5EX2.cpp) | The first press starts the timer; each later press logs a lap; holding the button 4 s resets |
| 3. LCD stopwatch | [`Lab5EX3.cpp`](src/Lab5EX3.cpp) | Shows the running time on line 1 and the state on line 2 |
| 4. Two-button lap timer (bonus) | [`Lab5EX4.cpp`](src/Lab5EX4.cpp) | Button 1 starts and records laps; button 2 stops and then scrolls saved laps; holding button 1 for 4 s resets |
| Helpers | [`lab_util.cpp`](src/lab_util.cpp) | `formatTime()` produces `MM:SS:mmm`; `formatPlace()` produces 1st/2nd/3rd/11th… (unit-tested in [`tests/`](../tests/test_lab_util.cpp)) |

## How the final version is structured (Exercise 4)

| State | Button 1 | Button 2 | Button 1 held 4 s |
|---|---|---|---|
| **STOPPED** | start → RUNNING | – | reset |
| **RUNNING** | save lap (`3rd: 00:12:345`) | stop → REVIEW | reset |
| **REVIEW** | clear laps, restart → RUNNING | show next saved lap | reset |

**The ISRs only set a flag.** Each button ISR does nothing but debounce (it ignores edges less than 200 ms after the previous one, using `millis()`) and set `button1_event` or `button2_event`. All state changes, the `std::vector<std::string>` of laps, and LCD writes happen in the main loop. Nothing is shared between threads except two `volatile bool`s.

**The LCD only redraws what changed.** Every character costs four I²C writes and about 4 ms of `delay()`. Exercise 3 cleared and redrew the screen every 100 ms, which flickers and slows the loop. Exercise 4 keeps the last text of each line, rewrites a line only when it changes, and pads lines to 16 characters instead of clearing.

## Review notes

- **Exercises 2 and 3 do too much inside the interrupt callback.** It calls `delay(200)`, prints with `cout`, and changes the state machine while the main loop is reading it. That works for a demo but is a data race. Exercise 4 is the version built to avoid it.
- **A long-press reset also logs a lap.** The rising edge registers as a lap before the 4 s hold is detected. A cleaner design would act on the button's release and measure how long it was held.
