
#include <Wire.h>

// ---------------- PIN CONFIGURATION ----------------

#define IR_SENSOR 2
#define RELAY_PIN 3

// PCF8574A I2C address
#define PCF8574_ADDRESS 0x38

// PCF8574 output mapping
#define LCD_RS 0
#define LCD_RW 1
#define LCD_EN 2

#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7

// IR sensor logic
#define HAND_DETECTED LOW

// ---------------- PCF8574 FUNCTIONS ----------------

byte pcfState = 0;

void pcfWrite(byte value) {
  pcfState = value;

  Wire.beginTransmission(PCF8574_ADDRESS);
  Wire.write(pcfState);
  Wire.endTransmission();
}

void lcdPulse() {
  pcfWrite(pcfState | (1 << LCD_EN));
  delayMicroseconds(2);

  pcfWrite(pcfState & ~(1 << LCD_EN));
  delayMicroseconds(50);
}

void lcdWrite4Bits(byte value) {

  pcfState &= ~(
    (1 << LCD_D4) |
    (1 << LCD_D5) |
    (1 << LCD_D6) |
    (1 << LCD_D7)
  );

  if (value & 0x01) pcfState |= (1 << LCD_D4);
  if (value & 0x02) pcfState |= (1 << LCD_D5);
  if (value & 0x04) pcfState |= (1 << LCD_D6);
  if (value & 0x08) pcfState |= (1 << LCD_D7);

  pcfWrite(pcfState);
  lcdPulse();
}

void lcdSend(byte value, bool isData) {

  if (isData)
    pcfState |= (1 << LCD_RS);
  else
    pcfState &= ~(1 << LCD_RS);

  // RW is always LOW (write mode)
  pcfState &= ~(1 << LCD_RW);

  lcdWrite4Bits(value >> 4);
  lcdWrite4Bits(value & 0x0F);
}

void lcdCommand(byte command) {
  lcdSend(command, false);
}

void lcdPrintChar(char character) {
  lcdSend(character, true);
}

void lcdPrint(const char *message) {
  while (*message) {
    lcdPrintChar(*message++);
  }
}

void lcdSetCursor(byte column, byte row) {

  byte address = (row == 0) ? 0x00 : 0x40;

  lcdCommand(0x80 | (address + column));
}

void lcdClear() {
  lcdCommand(0x01);
  delay(2);
}

// ---------------- LCD INITIALIZATION ----------------

void lcdInit() {

  delay(50);

  pcfWrite(0x00);

  // Initialize LCD in 4-bit mode
  lcdWrite4Bits(0x03);
  delay(5);

  lcdWrite4Bits(0x03);
  delayMicroseconds(150);

  lcdWrite4Bits(0x03);
  lcdWrite4Bits(0x02);

  lcdCommand(0x28); // 4-bit, 2 lines, 5x8 font
  lcdCommand(0x0C); // Display ON, cursor OFF
  lcdCommand(0x06); // Automatic cursor increment

  lcdClear();
}

// ---------------- SYSTEM SETUP ----------------

void setup() {

  pinMode(IR_SENSOR, INPUT);

  pinMode(RELAY_PIN, OUTPUT);

  // Keep pump OFF initially
  digitalWrite(RELAY_PIN, LOW);

  // Start I2C communication
  Wire.begin();

  // Initialize LCD
  lcdInit();

  // Startup message
  lcdSetCursor(0, 0);
  lcdPrint("HAND WASHING");

  lcdSetCursor(0, 1);
  lcdPrint("System Ready");

  delay(2000);

  lcdClear();

  lcdSetCursor(0, 0);
  lcdPrint("Hand Wash OFF");
}

// ---------------- MAIN PROGRAM ----------------

void loop() {

  int sensorValue = digitalRead(IR_SENSOR);

  if (sensorValue == HAND_DETECTED) {

    // Hand detected: Pump ON
    digitalWrite(RELAY_PIN, HIGH);

    lcdSetCursor(0, 0);
    lcdPrint("Hand Wash ON ");

  } else {

    // No hand: Pump OFF
    digitalWrite(RELAY_PIN, LOW);

    lcdSetCursor(0, 0);
    lcdPrint("Hand Wash OFF");

  }

  delay(100);
}
