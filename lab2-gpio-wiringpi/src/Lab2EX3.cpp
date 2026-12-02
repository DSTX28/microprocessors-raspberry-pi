//In this exercise, you will toggle an LED using a button switch.

//Use the digital I/O pins on the Raspberry Pi to read the state
//of the switch, and send the corresponding signal to the LED.

//Thoroughly comment your code and demonstrate to the lab instructor.


//Use g++ -std=c++11 -o Lab2_3 Lab2EX3.cpp -lwiringPi

#include <iostream>
#include <unistd.h>
#include <wiringPi.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;

void stop(int);
#define LED1 1		//WiringPi pin 1 is GPIO 18
#define BUTTON_PIN 4	//WiringPi pin 4 is GPIO 23
int main(){
	//Initialize the wiringPi library.
	signal(SIGINT, stop);
	wiringPiSetup();
	//Set digital pins to output/input.
	//Use pinMode(PIN, MODE);
	pinMode(LED1, OUTPUT);
	pinMode(BUTTON_PIN, INPUT);
	cout << "Press the button to toggle the LED (Ctrl+C to stop)..." << endl;

	//Set the state of the digital pins.
	int ledState = LOW;
	digitalWrite(LED1, ledState);
	int lastButtonState = digitalRead(BUTTON_PIN);
	while(true){
		//If there is a change in the state of the
		//switch, the state of the LED must also change.
		int buttonState = digitalRead(BUTTON_PIN);
		//detects a button press (HIGH to LOW transition)
		//change if active high instead of active low (low to high)
		if(lastButtonState == HIGH && buttonState == LOW){
			ledState = (ledState == LOW) ? HIGH : LOW;
			digitalWrite(LED1, ledState);
		}
		lastButtonState = buttonState;
		usleep(50000); // 50ms delay to debounce
	}
}

void stop(int sig){exit(1);}