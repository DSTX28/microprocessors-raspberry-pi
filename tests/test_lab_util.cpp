// Host unit tests for the Lab 5 stopwatch helpers (formatTime, formatPlace).
#include <cassert>
#include <iostream>
#include "../lab5-interrupt-stopwatch/src/lab_util.cpp"

static high_resolution_clock::time_point at(long long ms) {
    return high_resolution_clock::time_point(milliseconds(ms));
}

int main() {
    // MM:SS:mmm, zero-padded
    assert(formatTime(at(0), at(0)) == "00:00:000");
    assert(formatTime(at(0), at(1000)) == "00:01:000");
    assert(formatTime(at(500), at(61234)) == "01:00:734");
    assert(formatTime(at(0), at(59999)) == "00:59:999");
    assert(formatTime(at(0), at(10 * 60000 + 5 * 1000 + 7)) == "10:05:007");
    // fits the 16-character LCD line together with a place label
    assert(("12th: " + formatTime(at(0), at(3599999))).size() <= 16);

    // English ordinals, including the 11-13 exceptions
    const char* expect[][2] = {{"1","1st"},{"2","2nd"},{"3","3rd"},{"4","4th"},{"10","10th"},
        {"11","11th"},{"12","12th"},{"13","13th"},{"21","21st"},{"22","22nd"},{"23","23rd"},
        {"101","101st"},{"111","111th"},{"112","112th"},{"113","113th"}};
    for (auto& e : expect)
        assert(formatPlace(std::stoul(e[0])) == e[1]);

    std::cout << "lab_util: all tests passed\n";
    return 0;
}
