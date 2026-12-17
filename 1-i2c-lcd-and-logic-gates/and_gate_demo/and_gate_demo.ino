#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Create the LCD object
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Button inputs
const int button1 = 2; // Button 1 on D2
const int button2 = 3; // Button 2 on D3

void setup() {
  // Initialise the LCD
  lcd.init();
  lcd.backlight();

  // Set the buttons as inputs
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);

  // Show the start message
  lcd.setCursor(0, 0);
  lcd.print("AND Gate Demo");
}

void loop() {
  // Read the buttons
  int input1 = digitalRead(button1);
  int input2 = digitalRead(button2);

  // Compute the AND gate
  int andResult = input1 && input2;

  // Show the inputs
  lcd.setCursor(0, 1);
  lcd.print("In1:");
  lcd.print(input1);
  lcd.print(" In2:");
  lcd.print(input2);

  // Show the result
  lcd.setCursor(10, 1);
  lcd.print("Out:");
  lcd.print(andResult);

  delay(500); // Short delay for easier reading
}
