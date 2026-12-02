
// Daniel Shaheen and Dax Price
// Lab 5, Exercise 2
// g++ -std=c++14 Lab5EX2.cpp -o Lab5EX2 -lwiringPi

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

#include "lab_util.cpp"

using namespace std::chrono;
using namespace std;

int BUTTON = 26;

// State enum definition
enum State {
    STOPPED,
    RUNNING,
    RESET
};

// Global variables
State state;
high_resolution_clock::time_point begin_time;
unsigned int counter;

void press_button() {

    delay(200);

    if (state == STOPPED) {
        begin_time = high_resolution_clock::now();
        counter = 0;
        state = RUNNING;
        cout << "Stopwatch started." << endl;

    } else if (state == RUNNING) {
        counter++;
        high_resolution_clock::time_point hit_time = high_resolution_clock::now();
        string timestamp = formatTime(begin_time, hit_time);
        cout << formatPlace(counter) << " place: " << timestamp << endl;
    }
}

int main(){

    if (wiringPiSetup () == -1) exit (1);

    state = STOPPED;
    counter = 0;
    unsigned int button_time = 0;

    cout << "Holding for long time to reset" << endl;

    pinMode(BUTTON, INPUT);
    pullUpDnControl(BUTTON, PUD_DOWN);

    wiringPiISR(BUTTON, INT_EDGE_RISING, &press_button);

    while (1) {
        if (digitalRead(BUTTON) == HIGH) {
            button_time = 0;
            while (digitalRead(BUTTON) == HIGH) {
                delay(100);
                button_time += 100;

                if (button_time >= 4000) {
                    state = STOPPED;
                    counter = 0;
                    cout << "Stopwatch reset." << endl;

                    while (digitalRead(BUTTON) == HIGH) {
                        delay(50);
                    }
                    break;
                }
            }
        }

        delay(50);
    }

    return 0;
}