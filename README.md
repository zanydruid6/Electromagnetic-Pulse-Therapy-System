# Electromagnetic Pulse Therapy System

![Cover](cover.png)

Low cost pulsed electromagnetic field (PEMF) therapy prototype concept for pain relief and bone healing research, with Arduino control and a Proteus simulation.

## Files

- `Electromagnetic-Pulse-Therapy.ino` - cleaned Arduino sketch
- `Electromagnetic-Pulse-Therapy-Proteus.pdsprj` - Proteus simulation project
- `cover.png` - repository cover

## How it works

Two potentiometers set the displayed frequency value (0 to 1000 Hz) and duty cycle (0 to 100 percent). The Arduino drives a PWM output on pin 9 and a MOSFET or relay switch output on pin 10, shows both values on a 20x4 I2C LCD, and prints them to the serial monitor at 9600 baud. The switched coil stage generates the pulsed electromagnetic field.

## Components

- Arduino Nano in the hardware build, Arduino Uno R3 / ATmega328P in the Proteus model
- 20x4 I2C LCD display
- 2 potentiometers, frequency and duty cycle
- MOSFET or relay module coil switch
- Therapy coil (inductor)
- Li-ion battery pack with battery management system (BMS)
- DC buck converter
- LED indicator, switches, vero board
- Proteus model also includes LiPo battery, relay, red and aqua LEDs, resistors, capacitors and a 5.1 V zener diode

## Pin map

| Pin | Function |
| --- | --- |
| A0 | Frequency potentiometer |
| A1 | Duty cycle potentiometer |
| D9 | PWM output |
| D10 | MOSFET / relay switch |
| SDA / SCL | I2C LCD, address 0x27 |

## Notes on the code

The uploaded sketch and the code printed in the project book are the same. Two fixes were applied so it compiles: the missing `LiquidCrystal_I2C lcd` declaration was added, and LCD initialisation uses `lcd.init()` with backlight. The frequency potentiometer sets the displayed value; the actual pulse timing in this sketch comes from the PWM duty cycle and the switch delay, so true frequency control would need a timer based waveform stage.

## Safety disclaimer

Educational prototype only. This is not a certified medical device and must not be used for diagnosis or treatment. Electromagnetic field strength, coil heating, drive current, flyback protection, electrical isolation and battery safety must be measured and verified by a qualified engineer, and any human use would require medical and regulatory approval.
