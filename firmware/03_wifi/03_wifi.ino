// 03_wifi - Step 1: connects to Wi-Fi and prints the board's IP address.
#include <WiFi.h>
#include "secrets.h"   // your Wi-Fi name and password, never uploaded to GitHub

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) {   // give up after 20 seconds
      Serial.println("\nFailed: check the name, the password and that it is 2.4 GHz.");
      return;
    }
  }
  Serial.println();
  Serial.print("Connected. IP address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Signal strength: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}

void loop() {
}