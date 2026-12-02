// Dax Price and Daniel Shaheen
// Lab 4, Exercise 4
// g++ -std=c++14 Lab4EX4.cpp -o Lab4EX4 -lwiringPi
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
// ADDED: Lab specifies WiringPi pin 26 for the button input.
// NOTE: WiringPi pin numbers are different from BCM GPIO numbers.

// volatile: written by the ISR thread, read by the main loop
volatile int button_state = LOW;
volatile bool changed = false;

// ADDED: counter for how many times the button has been pressed
volatile int press_count = 0;
// ADDED: volatile because this variable is modified inside an ISR (interrupt callback).

// ------------------------------------------
// ADDED: Interrupt callback function
// Runs automatically on the selected edge(s).
// We keep it short: update state, update count, set a "changed" flag.
// ------------------------------------------
void buttonISR() {
    int state = digitalRead(BUTTON);  // ADDED: read current pin level

    // With our wiring the pin goes HIGH on a press, so count the HIGH edges.
    if (state == HIGH) {
        press_count++;
    }

    button_state = state;  // ADDED: save for main loop display logic
    changed = true;        // ADDED: tells main loop to refresh LCD
}

// Send an 16 bits data to LCD buffer
void write_word(int data){
    int temp = data;

    if (BLEN == 1)
        temp |= 0x08;  // ADDED: backlight ON (bit 3)
    else
        temp &= 0xF7;  // ADDED: backlight OFF (clear bit 3)

    /* Complete the code: write into the device using wiringPiI2CWrite */
    wiringPiI2CWrite(fd, temp);
    // ADDED: sends one byte to the LCD backpack over I2C using file descriptor fd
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
    // ADDED: 0x28 sets LCD to:
    // - 4-bit interface
    // - 2-line display
    // - 5x8 font

    delay(5);

    send_command(0x0C); // Enable display without cursor
    delay(5);

    /* Complete the code: Clear screen */
    send_command(0x01);
    // ADDED: clears display + resets cursor

    delay(5);
}

// Clear screen
void clear(){
    /* Complete the code:clear Screen */
    send_command(0x01);
    // ADDED: clear display command

    delay(5);
}

// Print the message on the lcd
void write(int x, int y, const char data[]){
    int addr, i;
    int tmp;

    if (x < 0) x = 0; 
    if (x > 15) x = 15;
    if (y < 0) y = 0; 
    if (y > 1) y = 1;

    /* Complete the code: Target address, Move cursor */
    addr = 0x80 + 0x40 * y + x;
    // ADDED:
    // DDRAM address map (16x2):
    // line 1 starts at 0x80, line 2 starts at 0xC0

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
    // ADDED: opens I2C communication with the LCD at address LCDAddr

    init();
    print_info();

    /* Complete here to print "PRESSED" or "NOT PRESSED"
       to the LCD screen using a hardware interrupt */

    // ADDED: configure the button as input
    pinMode(BUTTON, INPUT);

    // Our button switches the pin to 3.3 V and the board has a pull-down, so
    // pressed = HIGH and released = LOW (confirmed by the photos in report.pdf).
    // Revision: the submitted code enabled PUD_UP, which fights that pull-down;
    // PUD_DOWN matches the wiring.
    pullUpDnControl(BUTTON, PUD_DOWN);

    // ADDED: show initial status
    clear();
    write(0, 0, "NOT PRESSED");
    write(0, 1, "Time: 0");

    // ADDED: attach interrupt to the button pin
    // Using BOTH edges so we can update display on press and release.
    if (wiringPiISR(BUTTON, INT_EDGE_BOTH, &buttonISR) < 0) {
        perror("wiringPiISR failed");
        return 1;
    }

    while(true) {
        // ADDED: "changed" is our flag (Tip 7). ISR sets it; main loop checks it.
        if (changed) {
            changed = false; // ADDED: consume the update request

            char line2[17]; // ADDED: 16 chars + null terminator for 16x2 LCD
            // ADDED: sprintf builds a string like "Count: 5"
            snprintf(line2, sizeof line2, "Times: %d", press_count);

            clear();

            // ADDED: Show pressed/not pressed + press count
            if (button_state == HIGH) {
                write(0, 0, "PRESSED");
                write(0, 1, line2);
            } else {
                write(0, 0, "NOT PRESSED");
                write(0, 1, line2);
            }
        }

        delay(50); // ADDED: reduce CPU usage and limit LCD flicker
    }

    return 0;
}