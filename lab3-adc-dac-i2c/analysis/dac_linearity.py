"""Compare the measured 4-bit R-2R DAC output (Lab 3, Exercise 4) with the ideal transfer curve.

Data are the buffered-output readings from report.pdf. Ideal output assumes the GPIO
high level (3.3 V) as the ladder reference: Vout = 3.3 V * D / 16.

    python dac_linearity.py          # prints the summary and writes ../images/dac_linearity.png
"""
from pathlib import Path

import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

VREF = 3.3
code = np.arange(16)
ads1015 = np.array([0.486, 0.664, 0.608, 0.606, 0.688, 0.670, 0.680, 0.678,
                    0.560, 0.674, 0.592, 0.672, 0.670, 0.680, 0.670, 0.672])
elvis = np.array([-0.477, -0.069, 0.153, 0.204, 0.258, 0.266, 0.279, 0.303,
                  0.311, 0.318, 0.327, 0.315, 0.319, 0.338, 0.336, 0.361])
ideal = VREF * code / 16


def summary(name, v):
    steps = np.diff(v)
    slope, offset = np.polyfit(code, v, 1)
    print(f"{name:8s} span {v.min():+.3f} .. {v.max():+.3f} V | best-fit step {1000*slope:6.1f} mV/LSB "
          f"(ideal {1000*VREF/16:.1f}) | non-monotonic steps: {int((steps < 0).sum())}/15")
    return slope


def main():
    summary("ideal", ideal)
    summary("ADS1015", ads1015)
    summary("ELVIS", elvis)

    fig, ax = plt.subplots(figsize=(7, 4.2), dpi=150)
    ax.plot(code, ideal, "k--", lw=1.2, label="ideal  3.3 V · D/16")
    ax.plot(code, ads1015, "o-", color="#1f77b4", label="ADS1015 readback")
    ax.plot(code, elvis, "s-", color="#d62728", label="ELVIS III DMM")
    ax.set_xticks(code, [f"{c:04b}" for c in code], rotation=60, fontsize=8)
    ax.set_xlabel("DAC input code (b3 b2 b1 b0)")
    ax.set_ylabel("output voltage (V)")
    ax.set_title("4-bit R-2R DAC with LM358 buffer: measured vs ideal")
    ax.grid(alpha=0.3)
    ax.legend(frameon=False, fontsize=9)
    fig.tight_layout()
    out = Path(__file__).resolve().parent.parent / "images" / "dac_linearity.png"
    fig.savefig(out)
    print("wrote", out)


if __name__ == "__main__":
    main()
