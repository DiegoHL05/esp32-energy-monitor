// 05_rms_manual - Step 3: my own RMS calculation, current in amps.
const int   ADC_PIN = 34;
const int   N       = 2000;    // samples per measurement: about 0.5 s, 30 waves at 60 Hz
const float CAL     = 30.0;    // amps per volt: SCT-013-030 gives 1 V at 30 A (refined in Step 4)
const float MAINS_V = 127.0;   // nominal voltage in Mexico
int samples[N];

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  // 1. Record the samples in millivolts and add them up
  long sum = 0;
  for (int i = 0; i < N; i++) {
    samples[i] = analogReadMilliVolts(ADC_PIN);
    sum += samples[i];
    delayMicroseconds(200);
  }
  float mid = sum / (float)N;      // the average = the midpoint, in mV

  // 2. Subtract the midpoint, square, average, square root
  double sumSquares = 0;
  for (int i = 0; i < N; i++) {
    float d = samples[i] - mid;
    sumSquares += d * d;
  }
  float vrms  = sqrt(sumSquares / N) / 1000.0;   // RMS volts from the clamp
  float irms  = vrms * CAL;                       // amps
  float watts = irms * MAINS_V;                   // estimated power

  Serial.print("mid_mV:");    Serial.print(mid, 0);
  Serial.print("\tVrms:");    Serial.print(vrms, 4);
  Serial.print("\tIrms_A:");  Serial.print(irms, 3);
  Serial.print("\tP_est_W:"); Serial.println(watts, 0);
  delay(500);
}