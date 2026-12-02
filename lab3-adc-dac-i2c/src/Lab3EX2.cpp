//Use g++ -std=c++11 -o Lab3EX2 Lab3EX2.cpp -lwiringPi
//Differential, 4.096
// Daniel Shaheen

#include <iostream>
#include <iomanip>
#include <unistd.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;


int adcVal();
int adc;
void stop(int);

int main(){
	//Initialize the wiringPi Library.
	wiringPiSetup();

	while(true){
		signal(SIGINT, stop);
		//Read value from ADC
		int value = adcVal();   // signed (differential)

		//Print value to screen.
		// Differential range = +/-4.096V => LSB = 4.096/2048 = 0.002V (2mV)
		double volts = (double)value * 4.096 / 2048.0;

		//Convert data to milliVolts.
		double mV = volts * 1000.0;

		cout << fixed << setprecision(3)
		     << "The Differential input voltage (AIN0 - AIN1) is "
		     << volts << " V (" << mV << " mV)" << endl;

		//Slow the script speed down to gain better measurements.
		delay (100) ;
	}
}



//This function is used to read data from ADC1015
int adcVal(){

	uint16_t low, high, value;
    // Refer to the supplemental documents to find the parameters.
	adc = wiringPiI2CSetup(0x48);  //Address of ADS1015(HEX)

	// Config Register = 0x01
	// Config Parameter (Exercise 2): Differential AIN0-AIN1, PGA +/-4.096V
	// Resulting config = 0x83C1
	// Review note (see README): this call sends the low byte first, so the chip receives
	// 0xC183 unless the bytes are swapped (Exercise 1 passes its value pre-swapped).
	// 0xC183 decodes as AIN0 single-ended at +/-6.144 V, not differential +/-4.096 V.
	// To check on hardware: read register 0x01 back and swap its bytes.
	wiringPiI2CWriteReg16(adc, 0x01, 0x83C1);
	usleep(1000);
    uint16_t data = wiringPiI2CReadReg16(adc, 0x00); //Conversion Register(HEX)

	// Similarly, we reversed the high 8-bit and low 8-bit of the output data.
    low = (data & 0xFF00) >> 8;
    high = (data & 0x00FF) << 8;
    value = (high | low)>>4;
	if (value > 0x07FF)
        {
            value |= 0xF000;
        }
	return (int16_t) value;
}


void stop(int sig){exit(1);}
