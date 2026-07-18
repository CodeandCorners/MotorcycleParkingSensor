## Motorcycle parking sensor

Intended to be placed at the rear of the bike, facing outwards.
Configured to light up sequentially if distance decreases from object it is pointing at.

Some code is hard coded to be intended to be output in chunks of 8, split into chunks of 8
If you wish to change the distance threshold before the lights start: Amend this value that represents metres `const float SENSOR_START_THRESHOLD   = 2.0f;`


PlatformIO repo
Arduino base
C++

## How to use this repo
- clone repo
- setup hardware according to below
- connect hardware to laptop
- install vscode & platformIO extension
- run `pio run -e esp32dev -t upload -t monitor`

## Hardware
- ESP32 Dev board

- HC-SR04

Sensor VCC -> ESP32 VIN (5v)

Sensor GND -> ESP32 GND

Sensor Trigger -> ESP32 (hard coded) 5

Sensor Echo -> ESP32 (hard coded) 18

- MAX 7219

Sensor VCC -> ESP32 VIN (5v)

Sensor GND -> ESP32 GND

SENSOR DIN_PIN -> ESP32 (hard coded) 27

SENSOR CLK_PIN -> ESP32 (hard coded)  25

SENSOR CS_PIN ->ESP32 (hard coded) 26



# Iteration 1
- connect ESP32 to HC-SR04 on x pins
- println output based on threshold of x metres exceeded

# Iteration 2
- Amend threshold enum, increase and more verbose. Left in which has added complication to the code, but will be useful if different output is used in the future other than an 8x8 grid that needs columns and rows calculating.
- output to RGB MAX7219
- per 8th of threshold light up column


# Notes:
- Although I have not experienced issues as of yet, it is recommended to connect the HC-SR04 ECHO pin to a voltage divider before connecting to ESP32 GPIO pin.
- Build flags and build unflags for GNU added to support optional values
- Unsure whether `HARDWARE_TYPE = MD_MAX72XX::FC16_HW;` in  MAX7219.h is right but it works.