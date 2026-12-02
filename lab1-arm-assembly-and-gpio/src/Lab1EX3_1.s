/*
 * Lab 1, Exercise 3.1 - ARM assembly: load two registers, add, print.
 * Daniel Shaheen
 *
 * Build and run on the Raspberry Pi:
 *   as -g -o Lab1EX3_1.o Lab1EX3_1.s
 *   gcc -o Lab1EX3_1 Lab1EX3_1.o
 *   ./Lab1EX3_1            # prints 70
 *
 * Revision after review (see README): the submitted version ended with a raw
 * exit syscall (MOV R7,#1 / SVC 0). That skips the C library's exit path,
 * so stdout is never flushed: "./Lab1EX3_1 | cat" printed nothing. It also
 * overwrote R4 (callee-saved) and LR without saving them. main now saves
 * them and returns 0 to the C runtime like any C function.
 */

    .text
    .global main
    .extern printf

main:
    PUSH    {R4, LR}        // save callee-saved R4 and the return address (keeps SP 8-byte aligned)

    MOV     R3, #30         // R3 = 30
    MOV     R4, #40         // R4 = 40
    ADD     R3, R3, R4      // R3 = R3 + R4 = 70

    MOV     R1, R3          // printf arg 2: value to print
    LDR     R0, =string     // printf arg 1: format string
    BL      printf

    MOV     R0, #0          // return 0 from main
    POP     {R4, PC}        // restore R4 and return; libc exit() flushes stdout

    .data
string:
    .asciz "%d\n"
