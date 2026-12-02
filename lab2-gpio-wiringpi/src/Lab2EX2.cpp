//==============================================================
// Lab2EX2.cpp
//
// 4-Bit LED Binary Counter using Raspberry Pi GPIO (wiringPi)
//
// Counts from 0 to 15 in binary using 4 LEDs.
// If your circuit is wired "active-low" (common in labs):
//   LOW  = LED ON   (pin sinks current)
//   HIGH = LED OFF
//
// Compile:
// g++ -std=c++11 -o Lab2_2 Lab2EX2.cpp -lwiringPi
// Run:
// sudo ./Lab2_2
//==============================================================

#include <iostream>
#include <unistd.h>     // usleep
#include <wiringPi.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;

void stop(int);

// wiringPi pin definitions
const int LED1 = 1;  // WiringPi pin 1 is GPIO 18 (LSB)
const int LED2 = 4;  // WiringPi pin 4 is GPIO 23
const int LED3 = 5;  // WiringPi pin 5 is GPIO 24
const int LED4 = 6;  // WiringPi pin 6 is GPIO 25 (MSB)

// Because many lab LED circuits are active-low:
const int LED_ON  = LOW;
const int LED_OFF = HIGH;

int main() {
    // Allow Ctrl+C to exit cleanly
    signal(SIGINT, stop);

    // Initialize wiringPi using wiringPi pin numbering
    wiringPiSetup();

    // Set LED pins to output mode
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    pinMode(LED3, OUTPUT);
    pinMode(LED4, OUTPUT);

    // Start with all LEDs OFF (active-low => HIGH is OFF)
    digitalWrite(LED1, LED_OFF);
    digitalWrite(LED2, LED_OFF);
    digitalWrite(LED3, LED_OFF);
    digitalWrite(LED4, LED_OFF);

    cout << "Counting 0 to 15 in binary on 4 LEDs (Ctrl+C to stop)..." << endl;

    while (true) {
        for (int count = 0; count < 16; count++) {

            // Write each bit of 'count' to the corresponding LED.
            // Example: count = 5 -> binary 0101
            // LED4 LED3 LED2 LED1 = 0 1 0 1

            digitalWrite(LED1, (count & 0x01) ? LED_ON : LED_OFF); // bit0 (LSB)
            digitalWrite(LED2, (count & 0x02) ? LED_ON : LED_OFF); // bit1
            digitalWrite(LED3, (count & 0x04) ? LED_ON : LED_OFF); // bit2
            digitalWrite(LED4, (count & 0x08) ? LED_ON : LED_OFF); // bit3 (MSB)

            // Wait 1 second between numbers
            usleep(1000000);
        }
    }

    return 0;
}

void stop(int sig) {
    exit(0);
}
