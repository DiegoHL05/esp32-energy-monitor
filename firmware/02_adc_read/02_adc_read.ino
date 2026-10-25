// 02_adc_read - Steps 1 and 2: prints the raw reading and the voltage on GPIO 34.
const int ADC_PIN = 34;   // printed D34 on the board

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);   // readings from 0 to 4095
}

void loop() {
  int raw = analogRead(ADC_PIN);
  int millivolts = analogReadMilliVolts(ADC_PIN);
  Serial.print("raw:");
  Serial.print(raw);
  Serial.print("\tvolts:");
  Serial.println(millivolts / 1000.0, 3);
  delay(200);   // 5 readings per second
}