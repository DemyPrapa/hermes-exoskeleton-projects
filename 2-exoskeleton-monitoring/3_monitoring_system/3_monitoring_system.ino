#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Multiplexer select pins: choose the temperature sensor or the AND gate
const int S0 = 3;
const int S1 = 4;

// Multiplexer output
const int ANALOG_PIN = A0;

// Previous values, so the LCD only updates when something changes
float prevTemperature = -999;
int prevAndState = -1;

void selectChannel(int channel) {
  digitalWrite(S0, channel & 0x01);
  digitalWrite(S1, (channel >> 1) & 0x01);
}

void setup() {
  lcd.init();
  lcd.begin(16, 2);
  lcd.print("System Start");
  delay(2000);
  lcd.clear();

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
}

void loop() {
  // Channel 0: LM35 temperature sensor (10 mV per degree C)
  selectChannel(0);
  delay(100);
  int tempRaw = analogRead(ANALOG_PIN);
  float temperature = (tempRaw * 5.0 / 1023.0) * 100.0;

  if (abs(temperature - prevTemperature) > 0.5) {
    lcd.setCursor(0, 0);
    if (temperature < 0 || temperature > 100) {
      lcd.print("Temp Error!     ");
      lcd.backlight();
      lcd.setCursor(0, 1);
      lcd.print("Out of range    ");
    } else {
      lcd.print("Temp: ");
      lcd.print(temperature);
      lcd.print(" C     ");
    }
    prevTemperature = temperature;
  }

  // Channel 1: AND gate output
  selectChannel(1);
  delay(100);
  int andState = digitalRead(ANALOG_PIN);

  if (andState != prevAndState) {
    lcd.backlight();
    lcd.setCursor(0, 1);
    if (andState != 0 && andState != 1) {
      lcd.print("AND Error!      ");
    } else {
      lcd.print("AND Gate: ");
      lcd.print(andState ? "ON  " : "OFF ");
    }
    prevAndState = andState;
  }
  delay(500);
}
