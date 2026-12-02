// Dax Price and Daniel Shaheen
// Lab 4, Exercise 5
// g++ -std=c++14 Lab4EX5.cpp -o Lab4EX5 -lwiringPi
// Reference: http://wiringpi.com/reference/i2c-library/

#include <stdio.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <string.h>
#include <iostream>

using namespace std;

/* Complete the code: I2c address of LCD, some LCD i2c address might be 0x27 */
int LCDAddr = 0x3f;
// 0x3F confirmed with `i2cdetect -y 1` on our board. Many PCF8574 backpacks
// ship at 0x27 instead, so check with i2cdetect if the screen stays blank.

int BLEN = 1; // 1--open backlight.0--close backlight

int fd; // Linux file descriptor

/* Complete the code:Set button pin wPi26 */
int BUTTON = 26;
// ADDED: Lab says WiringPi pin 26 for the button.

// volatile: written by the ISR thread, read by the main loop
volatile int button_state = LOW;
volatile bool changed = false;

// ADDED: press counter (volatile because ISR modifies it)
volatile int press_count = 0;

// ADDED: simple debounce timing (in milliseconds)
volatile unsigned int last_isr_time = 0;

// ------------------------------------------
// ADDED: Interrupt callback
// Exercise 5 usually builds on Exercise 4 by making it more reliable.
// The biggest real-world issue is switch "bounce", so we debounce here.
// ------------------------------------------
void buttonISR() {
    unsigned int now = millis();  // ADDED: current time since program start (ms)

    // ADDED: debounce — ignore interrupts that happen too quickly after the last one
    if (now - last_isr_time < 150) return;  // 150ms is a safe lab-friendly debounce
    last_isr_time = now;

    button_state = digitalRead(BUTTON); // ADDED: read current state

    // with our wiring a press drives the pin HIGH
    if (button_state == HIGH) {
        press_count++;
    }

    changed = true; // ADDED: flag for main loop to update LCD
}

// Send an 16 bits data to LCD buffer
void write_word(int data){
    int temp = data;

    if ( BLEN == 1 )
        temp |= 0x08;   // ADDED: backlight ON bit
    else
        temp &= 0xF7;   // ADDED: backlight OFF bit

    /* Complete the code: write into the device using wiringPiI2CWrite */
    wiringPiI2CWrite(fd, temp);
    // ADDED: write one byte to LCD via I2C
}

// Send control command to lcd
void send_command(int comm){
    int buf;
    // Send bit7-4 firstly
    buf = comm & 0xF0;
    buf |= 0x04;            // RS = 0, RW = 0, EN = 1
    write_word(buf);
    delay(2);
    buf &= 0xFB;            // Make EN = 0
    write_word(buf);

    // Send bit3-0 secondly
    buf = (comm & 0x0F) << 4;
    buf |= 0x04;            // RS = 0, RW = 0, EN = 1
    write_word(buf);
    delay(2);
    buf &= 0xFB;            // Make EN = 0
    write_word(buf);
}

// Send character to lcd
void send_data(int data){
    int buf;
    // Send bit7-4 firstly
    buf = data & 0xF0;
    buf |= 0x05;            // RS = 1, RW = 0, EN = 1
    write_word(buf);
    delay(2);
    buf &= 0xFB;            // Make EN = 0
    write_word(buf);

    // Send bit3-0 secondly
    buf = (data & 0x0F) << 4;
    buf |= 0x05;            // RS = 1, RW = 0, EN = 1
    write_word(buf);
    delay(2);
    buf &= 0xFB;            // Make EN = 0
    write_word(buf);
}

// Initialize the lcd
void init(){
    send_command(0x33); // Initialize
    delay(5);
    send_command(0x32); // Initialize
    delay(5);

    /* Complete the code: 4bit mode 2 Lines & 5*8 dots */
    send_command(0x28);
    // ADDED: 4-bit mode, 2 lines, 5x8 dots

    delay(5);

    send_command(0x0C); // Enable display without cursor
    delay(5);

    /* Complete the code: Clear screen */
    send_command(0x01);
    // ADDED: clear display

    delay(5);
}

// Clear screen
void clear(){
    /* Complete the code:clear Screen */
    send_command(0x01);
    // ADDED: clear display + reset cursor

    delay(5);
}

// Print the message on the lcd
void write(int x, int y, const char data[]){
    int addr, i;
    int tmp;

    if (x < 0) x = 0; if (x > 15) x = 15;
    if (y < 0) y = 0; if (y > 1)  y = 1;

    /* Complete the code: Target address, Move cursor */
    addr = 0x80 + 0x40 * y + x;
    // ADDED: line 1 base 0x80, line 2 base 0xC0

    // Set the address
    send_command(addr);

    tmp = strlen(data);
    for (i = 0; i < tmp; i++){
        send_data(data[i]);
    }
}

void print_info()
{
    printf("\n");
    printf("|***************************|\n");
    printf("|    IIC 1602 LCD test      |\n");
    printf("| --------------------------|\n");
    printf("| | LCD |            | Pi   |\n");
    printf("| --------------------------|\n");
    printf("| | GND | connect to | GND  |\n");
    printf("| | VCC | connect to | 5V   |\n");
    printf("| | SDA | connect to | SDA.1|\n");
    printf("| | SCL | connect to | SCL.1|\n");
    printf("| --------------------------|\n");
    printf("|                   ECEN3213|\n");
    printf("|***************************|\n");
    printf("Program is running...\n");
    printf("Press Ctrl+C to end the program\n");
}

int main(){

    // Set up WiringPi
    if (wiringPiSetup () == -1) exit (1);

    // Init I2C, assign a buffer handler to variable fd
    fd = wiringPiI2CSetup(LCDAddr);

    init();
    print_info();

    /* Complete here to print "PRESSED" or "NOT PRESSED"
       to the LCD screen using a hardware interrupt */

    // ADDED: button pin setup
    pinMode(BUTTON, INPUT);

    // Our button switches the pin to 3.3 V and the board has a pull-down, so
    // pressed = HIGH and released = LOW (confirmed by the photos in report.pdf).
    // Revision: the submitted code enabled PUD_UP, which fights that pull-down;
    // PUD_DOWN matches the wiring.
    pullUpDnControl(BUTTON, PUD_DOWN);

    // ADDED: initial LCD message
    clear();
    write(0, 0, "NOT PRESSED");
    write(0, 1, "Count: 0");

    // ADDED: attach ISR. BOTH edges allows LCD to update on press/release.
    if (wiringPiISR(BUTTON, INT_EDGE_BOTH, &buttonISR) < 0) {
        perror("wiringPiISR failed");
        return 1;
    }

    while(true) {
        /* Check the flag status based on the Tip 7*/
        /* Display  "PRESSED and the press times " or Display  "NOT PRESSED" */

        // ADDED: main loop only updates LCD when ISR says something changed
        if (changed) {
            changed = false;

            char line2[17];
            snprintf(line2, sizeof line2, "Count: %d", press_count);
            // ADDED: sprintf builds the string for the 2nd LCD line

            clear();

            if (button_state == HIGH) {
                write(0, 0, "PRESSED");
                write(0, 1, line2);
            } else {
                write(0, 0, "NOT PRESSED");
                write(0, 1, line2);
            }
        }

        delay(50); // ADDED: reduces CPU usage and LCD flicker
    }

    return 0;
}