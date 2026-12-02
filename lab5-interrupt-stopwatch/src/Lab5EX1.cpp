// Daniel Shaheen and Dax Price
// Lab 5, Exercise 1
// g++ -std=c++14 Lab5EX1.cpp -o Lab5EX1

#include <stdio.h>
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

// Global variables
high_resolution_clock::time_point begin_time;
unsigned int counter;

int main() {

    begin_time = high_resolution_clock::now();
    counter = 0;

    high_resolution_clock::time_point hit_time;

    for (int i = 0; i < 30; i++) {

        sleep(1);
        counter++;

        hit_time = high_resolution_clock::now();

        string timestamp = formatTime(begin_time, hit_time);
        string place = formatPlace(counter);

        cout << place << " place: " << timestamp << endl;
    }

    return 0;
}