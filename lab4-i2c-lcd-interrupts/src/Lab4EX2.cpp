// Dax Price and Daniel Shaheen
// Lab 4, Exercise 2
// g++ -std=c++14 Lab4EX2.cpp -o Lab4EX2 -lwiringPi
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


/* Complete the code:Set button pin wPi 26 */
int BUTTON = 26;
// ADDED: This is the WiringPi pin number (wPi 26) requested by the lab.
// NOTE: WiringPi pin numbers are NOT the same as BCM GPIO numbers.

int button_state = LOW;

// Send an  16 bits data to LCD buffer
void write_word(int data){
    int temp = data;
    if ( BLEN == 1 )
        temp |= 0x08;
    else
        temp &= 0xF7;

    /* Complete the code: write into the device using wiringPiI2CWrite */
    wiringPiI2CWrite(fd, temp);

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
     // ADDED: 0x28 sets the LCD to:
    // - 4-bit data mode
    // - 2 display lines
    // - 5x8 font size
    delay(5);

    send_command(0x0C); // Enable display without cursor
    delay(5);

    /* Complete the code: Clear screen */
    send_command(0x01);
    // ADDED: 0x01 clears display + resets cursor
}

// Clear screen
void clear(){
    /* Complete the code:clear Screen */
    send_command(0x01);
    // ADDED: Reuse the LCD clear-display command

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
    // ADDED:
    // Line 1 starts at 0x80, line 2 starts at 0xC0 on a standard 16x2 LCD.
    // Adding x moves to the correct column.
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

    /* Complete the code: in the init function*/
    init();


    print_info();

    /* Complete here to detect state of Button pin
      and write "PRESSED" or "NOT PRESSED" to screen */
    // ADDED: Configure the button pin as an input
    pinMode(BUTTON, INPUT);
    // Our button switches the pin to 3.3 V and the board has a pull-down, so
    // pressed = HIGH and released = LOW (confirmed by the photos in report.pdf).
    // Revision: the submitted code enabled PUD_UP, which fights that pull-down;
    // PUD_DOWN matches the wiring.
    pullUpDnControl(BUTTON, PUD_DOWN);
    /*

    
    Tips:
    1) Set digital pins to input, Use pinMode(PIN, MODE);
    2) Read the state of pin: digitalRead(PIN);
    3) Fill the code in function init() , write(), clear(), write_word()
    4) Use write() to display the messages
    */
    // ADDED: continuously read button state and update LCD
    while (true) {
        button_state = digitalRead(BUTTON);

        clear(); // ADDED: clear screen before writing new message

        // pressed = HIGH with our wiring (see the pullUpDnControl note above)
        if (button_state == HIGH) {
            write(0, 0, "PRESSED");
            write(0, 1, "Button = HIGH");
            // ADDED: shows pressed status
        } else {
            write(0, 0, "NOT PRESSED");
            write(0, 1, "Button = LOW");
            // ADDED: shows not pressed status
        }

        delay(200); // ADDED: small delay to reduce flicker + CPU usage
    }
    return 0;
}