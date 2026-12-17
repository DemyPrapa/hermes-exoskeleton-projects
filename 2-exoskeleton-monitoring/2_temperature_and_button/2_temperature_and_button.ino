int temp_sensor = A0;
int red_led = 11;
int blue_led = 10;
int green_led = 8;
int button = 2;

float temp_signal;
float temperature;
float min_temp = 15.0;
float max_temp = 30.0;

int green_state = LOW;

void setup() {
  Serial.begin(9600);
  pinMode(temp_sensor, INPUT);
  pinMode(button, INPUT);
  pinMode(red_led, OUTPUT);
  pinMode(blue_led, OUTPUT);
  pinMode(green_led, OUTPUT);
}

void loop() {
  temp_signal = analogRead(temp_sensor);
  temperature = temp_signal * 500 / 1023.0;  // LM35: 10 mV per degree
  Serial.print(temperature);
  Serial.print(" C ");

  if (temperature > max_temp) {
    digitalWrite(red_led, HIGH);
    digitalWrite(blue_led, LOW);
    Serial.println("High temp");
  }
  else if (temperature < min_temp) {
    digitalWrite(red_led, LOW);
    digitalWrite(blue_led, HIGH);
    Serial.println("Low temp");
  }
  else {
    digitalWrite(red_led, LOW);
    digitalWrite(blue_led, LOW);
    Serial.println("Normal temp");
  }

  // each press turns the green LED on or off
  if (digitalRead(button) == HIGH) {
    green_state = !green_state;
    digitalWrite(green_led, green_state);
    delay(300);
  }

  delay(500);
}
