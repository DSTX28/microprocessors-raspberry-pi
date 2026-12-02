// Daniel Shaheen and Dax Price
// Lab 5, Exercise 4 Bonus
// g++ -std=c++14 Lab5EX4.cpp -o Lab5EX4 -lwiringPi

#include <stdio.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <string.h>
#include <chrono>
#include <ratio>
#include <ctime>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <unistd.h>
#include <vector>

/* include the file lab_util.cpp */
#include "lab_util.cpp"

using namespace std::chrono;
using namespace std;

/* I2c address of LCD, some LCD i2c address might be 0x27 */
int LCDAddr = 0x27;

int BLEN = 1; //1--open backlight.0--close backlight

int fd; // linux file descriptor

/* Set button pins */
int BUTTON1 = 26;   // start / hit / hold to reset
int BUTTON2 = 4;   // stop / review records

// State enum definition
enum State {
    STOPPED,
    RUNNING,
    REVIEW
};

// Global variables
State state;
high_resolution_clock::time_point begin_time;
high_resolution_clock::time_point stop_time;
unsigned int counter;
vector<string> records;
unsigned int review_index;

volatile bool button1_event = false;
volatile bool button2_event = false;


// Send an 16 bits data to LCD buffer
void write_word(int data){
    int temp = data;
    if ( BLEN == 1 )
        temp |= 0x08;
    else
        temp &= 0xF7;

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

    send_command(0x28);
    delay(5);

    send_command(0x0C); // Enable display without cursor
    delay(5);

    send_command(0x01);
}

// Clear screen
void clear(){
    send_command(0x01);
}

// Print the message on the LCD
void write(int x, int y, const char data[]){
    int addr, i;
    int tmp;
    if (x < 0) x = 0; if (x > 15) x = 15;
    if (y < 0) y = 0; if (y > 1)  y = 1;

    addr = 0x80 + 0x40 * y + x;

    // Set the address
    send_command(addr);

    tmp = strlen(data);
    for (i = 0; i < tmp; i++){
        send_data(data[i]);
    }
}

string fitLCD(string data) {
    if (data.length() > 16) {
        return data.substr(0, 16);
    }
    while (data.length() < 16) {
        data += " ";
    }
    return data;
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

void press_button1() {
    static unsigned int last_interrupt_time = 0;
    unsigned int interrupt_time = millis();

    if (interrupt_time - last_interrupt_time > 200) {
        button1_event = true;
    }

    last_interrupt_time = interrupt_time;
}

void press_button2() {
    static unsigned int last_interrupt_time = 0;
    unsigned int interrupt_time = millis();

    if (interrupt_time - last_interrupt_time > 200) {
        button2_event = true;
    }

    last_interrupt_time = interrupt_time;
}

int main(){

    // Set up WiringPi
    if (wiringPiSetup () == -1) exit (1);

    // Init I2C, assign a buffer handler to variable fd
    fd = wiringPiI2CSetup(LCDAddr);

    init();
    print_info();

    state = STOPPED;
    counter = 0;
    review_index = 0;

    pinMode(BUTTON1, INPUT);
    pinMode(BUTTON2, INPUT);
    pullUpDnControl(BUTTON1, PUD_DOWN);
    pullUpDnControl(BUTTON2, PUD_DOWN);

    wiringPiISR(BUTTON1, INT_EDGE_RISING, &press_button1);
    wiringPiISR(BUTTON2, INT_EDGE_RISING, &press_button2);

    string last_line1 = "";
    string last_line2 = "";

    while (1) {

        // Button 1 behavior
        if (button1_event) {
            button1_event = false;

            if (state == STOPPED) {
                begin_time = high_resolution_clock::now();
                counter = 0;
                review_index = 0;
                records.clear();
                state = RUNNING;
            }
            else if (state == RUNNING) {
                counter++;
                high_resolution_clock::time_point hit_time = high_resolution_clock::now();
                string timestamp = formatTime(begin_time, hit_time);
                string record = formatPlace(counter) + ": " + timestamp;
                records.push_back(record);
            }
            else if (state == REVIEW) {
                begin_time = high_resolution_clock::now();
                counter = 0;
                review_index = 0;
                records.clear();
                state = RUNNING;
            }
        }

        // Button 2 behavior
        if (button2_event) {
            button2_event = false;

            if (state == RUNNING) {
                stop_time = high_resolution_clock::now();
                state = REVIEW;
                review_index = 0;
            }
            else if (state == REVIEW) {
                if (!records.empty()) {
                    review_index++;
                    if (review_index >= records.size()) {
                        review_index = 0;
                    }
                }
            }
        }

        // Hold button 1 for 4 seconds to reset
        if (digitalRead(BUTTON1) == HIGH) {
            unsigned int button_time = 0;

            while (digitalRead(BUTTON1) == HIGH) {
                delay(100);
                button_time += 100;

                if (button_time >= 4000) {
                    state = STOPPED;
                    counter = 0;
                    review_index = 0;
                    records.clear();
                    button1_event = false;
                    button2_event = false;

                    last_line1 = "";
                    last_line2 = "";
                    clear();
                    write(0, 0, fitLCD("00:00:000").c_str());
                    write(0, 1, fitLCD("RESET").c_str());

                    while (digitalRead(BUTTON1) == HIGH) {
                        delay(50);
                    }

                    delay(300);
                    break;
                }
            }
        }

        // LCD output
        string line1;
        string line2;

        if (state == STOPPED) {
            line1 = "00:00:000";
            line2 = "STOPPED";
        }
        else if (state == RUNNING) {
            high_resolution_clock::time_point current_time = high_resolution_clock::now();
            line1 = formatTime(begin_time, current_time);

            if (records.empty()) {
                line2 = "RUNNING";
            } else {
                line2 = records.back();
            }
        }
        else { // REVIEW
            line1 = formatTime(begin_time, stop_time);

            if (records.empty()) {
                line2 = "No records";
            } else {
                line2 = records[review_index];
            }
        }

        line1 = fitLCD(line1);
        line2 = fitLCD(line2);

        if (line1 != last_line1) {
            write(0, 0, line1.c_str());
            last_line1 = line1;
        }

        if (line2 != last_line2) {
            write(0, 1, line2.c_str());
            last_line2 = line2;
        }

        delay(50);
    }

    return 0;
}
