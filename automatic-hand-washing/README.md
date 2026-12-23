# Automatic Hand Washing System

An Arduino UNO detects a hand with an IR sensor, switches a water pump through a relay, and shows the status on a 16x2 LCD. The LCD is driven through a PCF8574A over I2C **without an LCD library**.

## Parts
Arduino UNO, IR obstacle sensor, PCF8574A, LM016L LCD, relay, water pump

## Wiring
| From | To |
|---|---|
| IR OUT | D2 |
| Relay driver input | D3 |
| PCF8574A SDA (pin 15) | A4 |
| PCF8574A SCL (pin 14) | A5 |
| PCF8574A A0, A1, A2, VSS | GND |
| PCF8574A VDD (pin 16) | 5V |
| P0, P1, P2 | LCD RS, RW, E |
| P4, P5, P6, P7 | LCD D4, D5, D6, D7 |
| LCD VSS, VEE | GND |
| LCD VDD | 5V |

I2C address: `0x38`. Add 4.7k pull-up resistors on SDA and SCL.

## Safety
Drive the relay coil with a transistor and flyback diode, not directly from the Arduino. Give the pump its own power supply.
