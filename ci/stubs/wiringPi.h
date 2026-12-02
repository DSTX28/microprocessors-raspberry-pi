// Minimal host-side stand-in for wiringPi so the lab code can be compiled in CI.
// It only lets the code build; it does not simulate GPIO. On the Pi, link the real -lwiringPi.
#pragma once
// Plain C headers only, like the real wiringPi.h (C++ headers here would leak names such as
// std::ratio into lab code that uses `using namespace std`).
#include <stdint.h>   // the real header chain provides uint16_t etc.
#include <time.h>
#include <unistd.h>

#define INPUT 0
#define OUTPUT 1
#define PWM_OUTPUT 2
#define LOW 0
#define HIGH 1
#define PUD_OFF 0
#define PUD_DOWN 1
#define PUD_UP 2
#define INT_EDGE_SETUP 0
#define INT_EDGE_FALLING 1
#define INT_EDGE_RISING 2
#define INT_EDGE_BOTH 3
#define PWM_MODE_MS 0
#define PWM_MODE_BAL 1

inline int wiringPiSetup(void) { return 0; }
inline void pinMode(int, int) {}
inline void pullUpDnControl(int, int) {}
inline void digitalWrite(int, int) {}
inline int digitalRead(int) { return LOW; }
inline void pwmWrite(int, int) {}
inline void pwmSetMode(int) {}
inline void pwmSetRange(unsigned int) {}
inline void pwmSetClock(int) {}
inline int wiringPiISR(int, int, void (*)(void)) { return 0; }
inline void delay(unsigned int ms) { usleep(ms * 1000u); }
inline unsigned int millis(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned int)(ts.tv_sec * 1000u + ts.tv_nsec / 1000000u);
}
