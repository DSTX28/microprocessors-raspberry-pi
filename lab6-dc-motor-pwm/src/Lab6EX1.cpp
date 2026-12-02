// Daniel Shaheen
// Dax Price

#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
using namespace std;



// g++ -std=c++14 Lab6EX1.cpp -o Lab6EX1 -lwiringPi

int main(void){
    
    wiringPiSetup();

    // WiringPi pin numbers
    const int PWM_PIN = 26;   // GPIO12 hardware PWM
    const int IN1 = 4;        // direction pin 1
    const int IN2 = 5;        // direction pin 2

    /* 1. set mode for the three pins, the pin mode of the PWM pin should be PWM_OUTPUT */
    pinMode(PWM_PIN, PWM_OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);

    // Use the default PWM range of 0-1024 from the lab reference.
    int speed = 700;   // fixed motor speed

	/* 2. write HIGH or LOW to the two I/O pins to control the rotation direction */
    // First direction
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    
    /* 3. use function pwmWrite to control the motor speed. Refer to document pwm.pdf for more information. */
    pwmWrite(PWM_PIN, speed);
    delay(5000);   // run 5 seconds

    // Stop briefly before reversing
    pwmWrite(PWM_PIN, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    delay(1000);

    // Reverse direction
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    pwmWrite(PWM_PIN, speed);
    delay(5000);

    // Final stop
    pwmWrite(PWM_PIN, 0);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

    //tips:	run the code using sudo ./Lab6EX1

    return 0;
}

