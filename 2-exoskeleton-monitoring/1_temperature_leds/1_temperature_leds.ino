int temp_sensor = A0;
int red_led = 11;
int blue_led = 10;

float temp_signal;
float temperature;
float min_temp = 15.0;
float max_temp = 30.0;

void setup() {
  Serial.begin(9600);
  pinMode(temp_sensor, INPUT);
  pinMode(red_led, OUTPUT);
  pinMode(blue_led, OUTPUT);
}

void loop() {
  temp_signal = analogRead(temp_sensor);
  temperature = temp_signal * 500 / 1023.0;  // LM35: 10 mV per degree
  Serial.print(temperature);
  Serial.print(" C ");

  if (temperature > max_temp)
  {
    digitalWrite(red_led, HIGH);
    digitalWrite(blue_led, LOW);
    Serial.println("High temp");
  }
  else if (temperature < min_temp)
  {
    digitalWrite(blue_led, HIGH);
    digitalWrite(red_led, LOW);
    Serial.println("Low temp");
  }
  else {
    digitalWrite(blue_led, LOW);
    digitalWrite(red_led, LOW);
    Serial.println("Normal temp");
  }
  delay(1000);
}
