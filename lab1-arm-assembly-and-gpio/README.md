# Lab 1: Raspberry Pi, ARM Assembly and Basic I/O

📄 [Lab report (PDF)](report.pdf)

## What I did

| Exercise | Work | Result |
|---|---|---|
| 1. Linux commands | Managed files with `pwd`, `ls`, `mkdir`, `cp`, `mv`, `rm` and edited a text file | Working directory tree on the Pi |
| 2. Configuration | Joined the campus WPA2-Enterprise (PEAP) Wi-Fi, enabled SSH, developed remotely from VS Code | Headless development workflow |
| 3.1 ARM assembly | [`Lab1EX3_1.s`](src/Lab1EX3_1.s): loads 30 and 40 into registers, adds them, prints with `printf`; registers inspected in GDB | R3 = 70, R4 = 40 |
| 3.2 Compilation stages | [`Lab1EX3_2.cpp`](src/Lab1EX3_2.cpp) compiled by hand: `g++ -E` → `-S` → `-c` → link. The generated assembly is in [`Lab1EX3_2.gcc-output.s`](src/Lab1EX3_2.gcc-output.s) | Prints 70 |
| 4.1 GPIO output | [`Lab1EX4_1.sh`](src/Lab1EX4_1.sh) toggles GPIO 18 through `/sys/class/gpio` (LED + 230 Ω) | 100 ms on / 100 ms off = 5 Hz square wave on the scope |
| 4.2 GPIO input | [`Lab1EX4_2.sh`](src/Lab1EX4_2.sh) reads a button on GPIO 23 and mirrors it on the LED | LED and terminal message follow the button |

## Hand assembly vs compiler output

The two programs do the same thing. Comparing them shows what the compiler adds:

- **Hand-written:** two `MOV`s and an `ADD`, kept in registers.
- **`gcc -O0`:**
  - sets up a frame pointer;
  - stores `a` and `b` on the stack (`str r3, [fp, #-8]`) and reloads them before the add;
  - calls the mangled `std::ostream::operator<<` (`_ZNSolsEi`);
  - emits a static constructor (`_GLOBAL__sub_I_main`) that initializes `std::cout` before `main` runs.

## Review notes

**The assembly program lost its output when piped.** The submitted `Lab1EX3_1.s` ended like this:

```asm
    MOV R7, #1      @ Linux exit syscall
    SVC 0
```

That system call ends the process immediately and skips the C library's `exit()`.

- **When stdout is a terminal:** `printf` output is line-buffered, so `70\n` had already been written. It worked in the lab.
- **When stdout is a pipe or file:** stdio is fully buffered and the buffer is never flushed, so `./Lab1EX3_1 | cat` prints nothing.

The same code also overwrote R4 (callee-saved under the ARM calling convention, AAPCS) and LR without saving them.

**The fix:** `PUSH {R4, LR}` at entry, then `MOV R0, #0` / `POP {R4, PC}` to return to the C runtime like any C `main`. CI cross-compiles both versions and runs them under QEMU:

- the revised one prints `70` through a pipe;
- the submitted one ([`tests/fixtures`](../tests/fixtures/Lab1EX3_1_submitted.s)) prints nothing.

**The GPIO scripts never released the pin.** The `unexport` line sat after an infinite loop, so it never ran. Both scripts now `trap` Ctrl+C to turn the LED off and unexport the pins.
