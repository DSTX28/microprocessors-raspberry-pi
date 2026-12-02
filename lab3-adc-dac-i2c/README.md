# Lab 3: Analog-to-Digital and Digital-to-Analog Conversion

📄 [Lab report (PDF)](report.pdf)

The Pi has no analog inputs, so this lab adds an **ADS1015 12-bit ADC** over I²C and builds a **4-bit R-2R ladder DAC** driven by four GPIO pins.

| Exercise | Code | What it does |
|---|---|---|
| 1. Single-ended ADC | [`Lab3EX1.cpp`](src/Lab3EX1.cpp) | Potentiometer wiper → AIN0. Writes the config register, reads the conversion register, swaps the bytes, shifts right by 4 for the 12-bit result, scales by 6.144 V / 2048 |
| 2. Differential ADC | [`Lab3EX2.cpp`](src/Lab3EX2.cpp) | Measures AIN0 − AIN1, sign-extending the 12-bit two's-complement result (`if (v > 0x07FF) v \|= 0xF000`) |
| 3–4. R-2R DAC + readback | [`Lab3EX3.cpp`](src/Lab3EX3.cpp) | Steps GPIO 25/24/23/18 through codes 0000–1111, one per second, and reads the output back through the ADS1015. Exercise 4 adds an LM358 voltage follower between the ladder and the meters |

## Results

| Exercise 1 (single-ended) | |
|---|---|
| Min / max voltage seen | 3.405 V / 5.214 V |

| Exercise 2 (differential, ±4.096 V range) | Normal wiring | Inputs swapped |
|---|---|---|
| Min | 0.000 V | −4.094 V |
| Max | 4.094 V | 0.000 V |

Swapping the inputs flips the sign as expected. 4.094 V is the top code (2047 × 2 mV), so the reading hit full scale.

## What went wrong with the DAC

An ideal 4-bit R-2R ladder gives V<sub>out</sub> = V<sub>ref</sub> · D / 16. With the 3.3 V GPIO level as V<sub>ref</sub>, that is 206 mV per step and 3.09 V at code 1111. My measurements, plotted by [`analysis/dac_linearity.py`](analysis/dac_linearity.py):

<p align="center"><img src="images/dac_linearity.png" width="640" alt="Measured DAC output vs ideal: both measurements stay below 0.7 V"></p>

| | Span | Best-fit step | Steps that went down |
|---|---|---|---|
| Ideal | 0 → 3.09 V | 206 mV | 0 / 15 |
| ADS1015 readback | 0.49 → 0.69 V | 5 mV | 8 / 15 |
| ELVIS III DMM | −0.48 → +0.36 V | 32 mV | 2 / 15 |

Neither measurement tracks the input code. In the lab the TA checked our code and wiring and had us move on to Exercise 4. Adding the buffer did not fix it either: the table above is the buffered data. Looking back, I see three separate clues:

1. **The two meters disagree with each other.** The ADS1015 sits flat around 0.67 V. The DMM rises smoothly but levels off near 0.3 V. If both were measuring the same node, they would roughly agree. So at least one was probably not connected where we thought.
2. **The DMM reads −0.48 V at code 0000.** A ladder with all inputs at 0 V cannot produce a negative voltage. That points to the DMM's common lead and the Pi's ground being at different potentials, or the leads being reversed.
3. **The ADC configuration byte order (found when reviewing the code).**
   - `wiringPiI2CWriteReg16()` sends the low byte first; the ADS1015 expects the high byte first.
   - Exercise 1 accounts for this by passing 0xC5C1, which the chip receives as 0xC1C5: AIN0 single-ended, ±6.144 V. Correct.
   - Exercises 2–3 pass the datasheet value 0x83C1 unswapped, so the chip should receive **0xC183**: AIN0 single-ended at ±6.144 V, while the code scales as differential ±4.096 V.
   - This alone would only scale readings by 1.5×; it cannot explain a flat line. It also conflicts with the negative Exercise 2 readings above, so I have **not** changed the code. The check is to read register 0x01 back on hardware and swap its bytes.

**What I'd do next time:** verify the ladder with the DMM alone before adding the ADC; measure every reading against the Pi's GND pin; read back the ADC config register to confirm the mode; and run a quick check like the plot above during the lab, not after.

## Review notes

- Renamed the global `ratio` in `Lab3EX3.cpp` to `dac_code`. Combined with `using namespace std`, the old name collides with `std::ratio` on newer compilers; it compiled on the Pi (GCC 10) but fails with clang/libc++.
- Added byte-order comments to all three files. The register values themselves are unchanged.
