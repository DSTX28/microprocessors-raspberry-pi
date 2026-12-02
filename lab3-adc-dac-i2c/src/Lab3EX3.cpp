//In this exercise, you will be measuring the analog
//voltages of a compounded circuit.

//Use your code from previous exercises to perform this.

//Print the values to the terminal screen.

//Thoroughly comment your code and demonstrate to the
//lab instructor.

//Use g++ -std=c++11 -o Lab3EX3 Lab3EX3.cpp -lwiringPi
// Daniel Shaheen

#include <iostream>
#include <unistd.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <signal.h>
#include <stdlib.h>
using namespace std;


int adc;
int dac_code;   // was `ratio`; with `using namespace std` that name collides with std::ratio on newer compilers
void stop(int);

int adcVal();   // (needed so it compiles)

int main(){
	//Initialize the wiringPi Library.
    signal(SIGINT, stop);
	wiringPiSetup();

	//Set mode of digital pins.
	// wiringPi pin mapping:
	// GPIO18 -> wiringPi 1  (LSB)
	// GPIO23 -> wiringPi 4
	// GPIO24 -> wiringPi 5
	// GPIO25 -> wiringPi 6  (MSB)
	int PIN18 = 1;
	int PIN23 = 4;
	int PIN24 = 5;
	int PIN25 = 6;

	pinMode(PIN18, OUTPUT);
	pinMode(PIN23, OUTPUT);
	pinMode(PIN24, OUTPUT);
	pinMode(PIN25, OUTPUT);

	while(true){

		//Place the values for 0 - 15 here.
		for(dac_code = 0; dac_code <= 15; dac_code++){

			// Output bits in order: PIN25(MSB) PIN24 PIN23 PIN18(LSB)
			digitalWrite(PIN25, (dac_code >> 3) & 0x1);
			digitalWrite(PIN24, (dac_code >> 2) & 0x1);
			digitalWrite(PIN23, (dac_code >> 1) & 0x1);
			digitalWrite(PIN18, (dac_code >> 0) & 0x1);

			// Let the ladder settle a moment
			delay(10);

			// Read ADC and convert to voltage (differential +/-4.096V like Ex2)
			int raw = adcVal();

			// Convert to millivolts without extra headers:
			// volts = raw * 4.096 / 2048
			// mV    = raw * 4096  / 2048
			long mv = (long)raw * 4096L / 2048L;

			// Print XXXX as 4-bit binary
			char b3 = ((dac_code >> 3) & 1) ? '1' : '0';
			char b2 = ((dac_code >> 2) & 1) ? '1' : '0';
			char b1 = ((dac_code >> 1) & 1) ? '1' : '0';
			char b0 = ((dac_code >> 0) & 1) ? '1' : '0';

			// Print X.XXX formatting using integer mV
			long abs_mv = (mv < 0) ? -mv : mv;
			long whole = abs_mv / 1000;
			long frac  = abs_mv % 1000;

			cout << "The converted analog voltage for the binary input "
			     << b3 << b2 << b1 << b0
			     << " to R-2R ladder is "
			     << (mv < 0 ? "-" : "")
			     << whole << ".";
			if(frac < 100) cout << "0";
			if(frac < 10)  cout << "0";
			cout << frac << endl;

			// each number lasting 1 second
			delay(1000);
		}
	}
}


//This function is used to read data from ADS1015
int adcVal(){

	uint16_t low, high, value;
    // Refer to the supplemental documents to find the parameters.
	adc = wiringPiI2CSetup(0x48);              //Address of ADS1015(HEX)
	// Review note (see README): this call sends the low byte first, so the chip receives
	// 0xC183 unless the bytes are swapped (Exercise 1 passes its value pre-swapped).
	// 0xC183 decodes as AIN0 single-ended at +/-6.144 V, not differential +/-4.096 V.
	// To check on hardware: read register 0x01 back and swap its bytes.
	wiringPiI2CWriteReg16(adc, 0x01, 0x83C1);  //Configuration Register + Parameter
	usleep(1000);
    uint16_t data = wiringPiI2CReadReg16(adc, 0x00); //Conversion Register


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
