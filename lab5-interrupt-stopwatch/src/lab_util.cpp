// Daniel Shaheen and Dax Price
// Lab 5 Utility File

#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>

using namespace std;
using namespace std::chrono;

string formatTime(high_resolution_clock::time_point begin_time,
                  high_resolution_clock::time_point hit_time) {
    auto elapsed = duration_cast<milliseconds>(hit_time - begin_time).count();

    int min = elapsed / 60000;
    int sec = (elapsed % 60000) / 1000;
    int milli = elapsed % 1000;

    stringstream ss;
    ss << setfill('0') << setw(2) << min << ":"
       << setfill('0') << setw(2) << sec << ":"
       << setfill('0') << setw(3) << milli;

    return ss.str();
}

string formatPlace(unsigned int place) {
    if (place % 100 >= 11 && place % 100 <= 13) {
        return to_string(place) + "th";
    }

    switch (place % 10) {
        case 1: return to_string(place) + "st";
        case 2: return to_string(place) + "nd";
        case 3: return to_string(place) + "rd";
        default: return to_string(place) + "th";
    }
}