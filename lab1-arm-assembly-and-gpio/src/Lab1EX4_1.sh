#!/bin/bash
# Lab 1, Exercise 4.1 - blink an LED on GPIO 18 through the sysfs GPIO interface.
# Daniel Shaheen. Reference: Derek Molloy, "Exploring Raspberry Pi".
#
# Revision after review: the submitted script had the unexport line after an
# infinite loop, so it never ran and the pin stayed exported after Ctrl+C.
# A trap now turns the LED off and releases the pin on exit.

GPIO=18

cleanup() {
    echo 0 > /sys/class/gpio/gpio$GPIO/value
    echo $GPIO > /sys/class/gpio/unexport
    exit 0
}
trap cleanup INT TERM

# Export the pin to userspace (skip if a previous run left it exported)
[ -d /sys/class/gpio/gpio$GPIO ] || echo $GPIO > /sys/class/gpio/export

# Set the pin as an output
echo out > /sys/class/gpio/gpio$GPIO/direction

while true; do
    echo 1 > /sys/class/gpio/gpio$GPIO/value   # LED on
    sleep 0.1                                   # 100 ms
    echo 0 > /sys/class/gpio/gpio$GPIO/value   # LED off
    sleep 0.1                                   # 100 ms -> 5 Hz blink, 50% duty
done
