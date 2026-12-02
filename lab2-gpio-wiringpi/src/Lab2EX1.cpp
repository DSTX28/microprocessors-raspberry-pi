//In this exercise, you will turn on the two LEDs.

//Use the digital I/O pins on the Raspberry Pi to send
//power to the LED. Complete the circuit as listed in
//the lab document.

//Thoroughly comment your code and demonstrate to the lab inststructor.

//Use g++ -std=c++11 -o Lab2_1 Lab2EX1.cpp -lwiringPi

#include <iostream>
#include <unistd.h>
#include <wiringPi.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;

#define LED1 1		//WiringPi pin 1 is GPIO 18
#define LED2 4		//WiringPi pin 4 is GPIO 23
int main(){
	//Initialize the wiringPi library.
	
	wiringPiSetup();			// Initialized to refer to pins by WiringPi number
	//wiringPiSetupGpio();		// Initialized to refer to pins by GPIO number (not recommended)

	//Set digital pins to output.
	//Use pinMode(PIN, MODE);
	pinMode(LED1, OUTPUT);
	pinMode(LED2, OUTPUT);
	// Write signal to I/O pins
	//Use digitalWrite(PIN, Value);
	digitalWrite(LED1, HIGH);
	digitalWrite(LED2, HIGH);
	cout << "LEDs are ON" << endl;

	while(true){
		//Infinite loop to keep the program running
		sleep(1); 
	}

	return 0;
}