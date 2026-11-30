// 06_emonlib - Step 3: the same measurement with the EmonLib library, for comparison.
#include "EmonLib.h"
EnergyMonitor emon;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  emon.current(34, 30.0);   // pin, calibration: 30 A per volt
}

void loop() {
  double irms = emon.calcIrms(1480);   // 1480 samples
  Serial.print("emonlib_Irms_A:");
  Serial.println(irms, 3);
  delay(500);
}