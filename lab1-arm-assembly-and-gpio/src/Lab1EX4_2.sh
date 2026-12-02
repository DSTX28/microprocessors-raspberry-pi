#!/bin/bash
# Lab 1, Exercise 4.2 - read a push button (GPIO 23) and mirror it on an LED (GPIO 18).
# Daniel Shaheen
LED_GPIO=18
BTN_GPIO=23

cleanup() {
  echo 0 > /sys/class/gpio/gpio$LED_GPIO/value
  echo $LED_GPIO > /sys/class/gpio/unexport
  echo $BTN_GPIO > /sys/class/gpio/unexport
  exit 0
}
trap cleanup INT TERM

# Export only if not already exported
[ -d /sys/class/gpio/gpio$LED_GPIO ] || echo $LED_GPIO > /sys/class/gpio/export
[ -d /sys/class/gpio/gpio$BTN_GPIO ] || echo $BTN_GPIO > /sys/class/gpio/export

echo out > /sys/class/gpio/gpio$LED_GPIO/direction
echo in  > /sys/class/gpio/gpio$BTN_GPIO/direction

while :; do
  vari=$(cat /sys/class/gpio/gpio$BTN_GPIO/value)

  if [ "$vari" -eq 1 ]; then
    echo 1 > /sys/class/gpio/gpio$LED_GPIO/value
    echo "The button is pressed"
  else
    echo 0 > /sys/class/gpio/gpio$LED_GPIO/value
    echo "The button is not pressed"
  fi

  sleep 0.2
done
