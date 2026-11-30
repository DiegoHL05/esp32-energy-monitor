// 04_raw_waveform - Step 3: records 200 quick readings, then prints them for the Serial Plotter.
const int ADC_PIN = 34;
const int N = 200;
int samples[N];

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  for (int i = 0; i < N; i++) {      // record first, so the timing is even
    samples[i] = analogRead(ADC_PIN);
    delayMicroseconds(200);
  }
  for (int i = 0; i < N; i++) {      // then print
    Serial.print("raw:");
    Serial.println(samples[i]);
  }
  delay(1000);
}