/*
  Electromagnetic Pulse Therapy System
  Arduino sketch cleaned from new_final_pemf.ino.

  Controls:
    A0  frequency potentiometer (display value, 0 to 1000 Hz)
    A1  duty cycle potentiometer (0 to 100 percent)
    D9  PWM output
    D10 MOSFET / relay switch output
    I2C 20x4 LCD (address 0x27, change if your module differs)

  Safety: educational prototype only. Not a certified medical device.
  Do not use for diagnosis or treatment. Coil drive current, heating,
  flyback protection, isolation and field strength must be verified by a
  qualified engineer before any powered testing.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const int frequencyPin = A0;
const int dutyCyclePin = A1;
const int pwmPin = 9;
const int switchPin = 10;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(pwmPin, OUTPUT);
  pinMode(switchPin, OUTPUT);
  pinMode(frequencyPin, INPUT);
  pinMode(dutyCyclePin, INPUT);
}

void loop() {
  int frequencyValue = analogRead(frequencyPin);
  int frequency = map(frequencyValue, 0, 1023, 0, 1000);

  int dutyCycleValue = analogRead(dutyCyclePin);
  int dutyCycle = map(dutyCycleValue, 0, 1023, 0, 255);
  int dutyPercent = map(dutyCycle, 0, 255, 0, 100);

  analogWrite(pwmPin, dutyCycle);
  digitalWrite(switchPin, HIGH);

  int delayTime = map(dutyCycle, 0, 255, 0, 1000);
  delay(delayTime);

  digitalWrite(switchPin, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Frequency: ");
  lcd.print(frequency);
  lcd.print(" Hz");
  lcd.setCursor(0, 1);
  lcd.print("Duty Cycle: ");
  lcd.print(dutyPercent);
  lcd.print("%");

  Serial.print("Frequency: ");
  Serial.print(frequency);
  Serial.print(" Hz, ");
  Serial.print("Duty Cycle: ");
  Serial.print(dutyPercent);
  Serial.println(" %");

  delay(100);
}
