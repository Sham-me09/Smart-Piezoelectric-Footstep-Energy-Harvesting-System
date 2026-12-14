#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD 16x2 (I2C Address: 0x27)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int voltageSensorPin = A0;

float voltage = 0.0;
int milliVoltage = 0;

// Step Counter
unsigned long stepCount = 0;
bool stepDetected = false;

// Adjust this value according to your sensor
const int threshold = 100;

void setup() {

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Footstep Power");

  delay(2000);

  lcd.clear();

  Serial.begin(9600);
}

void loop() {

  int sensorValue = analogRead(voltageSensorPin);

  // Convert to millivolts
  voltage = (sensorValue * 5000.0) / 1023.0;
  milliVoltage = (int)voltage;

  // Count one step when voltage crosses threshold
  if (milliVoltage > threshold && !stepDetected) {
    stepCount++;
    stepDetected = true;
  }

  if (milliVoltage < threshold) {
    stepDetected = false;
  }

  // Serial Monitor
  Serial.print("Voltage: ");
  Serial.print(milliVoltage);
  Serial.print(" mV   ");

  Serial.print("Steps: ");
  Serial.println(stepCount);

  // LCD Line 1
  lcd.setCursor(0, 0);
  lcd.print("Volt:");
  lcd.setCursor(5, 0);
  lcd.print("     ");
  lcd.setCursor(5, 0);
  lcd.print(milliVoltage);
  lcd.print("mV");

  // LCD Line 2
  lcd.setCursor(0, 1);
  lcd.print("Steps:");
  lcd.setCursor(6, 1);
  lcd.print("      ");
  lcd.setCursor(6, 1);
  lcd.print(stepCount);

  delay(100);
}
