// Daniel Shaheen
// Dax Price

#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
using namespace std;


// g++ -std=c++14 Lab6EX2.cpp -o Lab6EX2 -lwiringPi

int main(void){
    
    wiringPiSetup();

    // WiringPi pin numbers
    const int PWM_PIN = 26;   // GPIO12 hardware PWM
    const int IN1 = 4;        // direction pin 1
    const int IN2 = 5;        // direction pin 2
    const int S1 = 0;         // button 1: start/stop
    const int S2 = 2;         // button 2: speed control

    /* 1. set mode for the three I/O pins, the pin mode of the PWM pin should be PWM_OUTPUT */
    pinMode(PWM_PIN, PWM_OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(S1, INPUT);
    pinMode(S2, INPUT);

    // Enable internal pull-up resistors for the buttons.
    // This assumes each button connects the pin to GND when pressed.
    pullUpDnControl(S1, PUD_UP);
    pullUpDnControl(S2, PUD_UP);

    // Choose one direction of rotation for Exercise 2
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    // Speed levels from low to full speed
    int speeds[4] = {256, 512, 768, 1024};
    int speedIndex = 0;

    bool motorRunning = false;
    pwmWrite(PWM_PIN, 0);

    int lastS1 = HIGH;
    int lastS2 = HIGH;

    while(1){
       
        // control the motor using two buttons 

        int currentS1 = digitalRead(S1);
        int currentS2 = digitalRead(S2);

        // Button 1: start/stop motor
        if (currentS1 == LOW && lastS1 == HIGH) {
            motorRunning = !motorRunning;

            if (motorRunning) {
                pwmWrite(PWM_PIN, speeds[speedIndex]);
            } else {
                pwmWrite(PWM_PIN, 0);
            }

            delay(250); // debounce
        }

        // Button 2: increase speed each press until full speed, then wrap back to low
        if (currentS2 == LOW && lastS2 == HIGH) {
            speedIndex++;
            if (speedIndex > 3) {
                speedIndex = 0;
            }

            if (motorRunning) {
                pwmWrite(PWM_PIN, speeds[speedIndex]);
            }

            delay(250); // debounce
        }

        lastS1 = currentS1;
        lastS2 = currentS2;
    }
    return 0;
}
