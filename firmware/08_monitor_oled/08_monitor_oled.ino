// 07_monitor - Steps 4 and 6: calibrated current and power, sent to Google Sheets every 10 s.
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "secrets.h"   // WIFI_SSID, WIFI_PASSWORD, SCRIPT_URL
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);   // 128 x 64 pixels

// ---- Settings you change in Steps 4 and 6 ----
int   TURNS = 3;      // 1 = clamp on X1, 10 = clamp on X10
const float MAINS_V = 127.0;
float CAL = 31.6;          // 9.85 ÷ 0.312 (noise-corrected heating Vrms)
float NOISE_VRMS = 0.019;  // average of tonight's unplugged readings
const unsigned long LOG_EVERY_MS = 10000;  // a reading every 2 s while calibrating

const int ADC_PIN = 34;
const int N = 2000;
int samples[N];
unsigned long lastLog = 0;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Wi-Fi connecting");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " failed, will retry");
}

// Records N samples and returns the RMS volts from the clamp (before noise removal)
float measureVrms() {
  long sum = 0;
  for (int i = 0; i < N; i++) {
    samples[i] = analogReadMilliVolts(ADC_PIN);
    sum += samples[i];
    delayMicroseconds(200);
  }
  float mid = sum / (float)N;
  double sumSquares = 0;
  for (int i = 0; i < N; i++) {
    float d = samples[i] - mid;
    sumSquares += d * d;
  }
  return sqrt(sumSquares / N) / 1000.0;
}

void sendToSheet(float vrms, float irms, float watts) {
  connectWiFi();
  if (WiFi.status() != WL_CONNECTED) return;
  WiFiClientSecure client;
  client.setInsecure();   // skips the certificate check; fine for this project
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  String url = String(SCRIPT_URL) + "?irms=" + String(irms, 3) +
               "&watts=" + String(watts, 1) + "&vrms=" + String(vrms, 4);
  if (http.begin(client, url)) {
    int code = http.GET();
    Serial.print("Sheet: HTTP ");
    Serial.println(code);   // 200 = row added
    http.end();
  }
}

void showOnDisplay(float irms, float watts) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Energy monitor");
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(irms, 2);
  display.print(" A");
  display.setCursor(0, 44);
  display.print(watts, 0);
  display.print(" W");
  display.display();
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
    Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }
  display.clearDisplay();
  display.display();
  connectWiFi();
}

void loop() {
  if (lastLog == 0 || millis() - lastLog >= LOG_EVERY_MS) {
    lastLog = millis();
    float vrmsRaw = measureVrms();
    float clean   = vrmsRaw * vrmsRaw - NOISE_VRMS * NOISE_VRMS;   // remove the noise floor
    float vrms    = clean > 0 ? sqrt(clean) : 0.0;
    float irms    = vrms * CAL / TURNS;
    float watts   = irms * MAINS_V;

    Serial.print("Vrms_raw:");  Serial.print(vrmsRaw, 4);
    Serial.print("\tIrms_A:");  Serial.print(irms, 3);
    Serial.print("\tP_est_W:"); Serial.println(watts, 0);
    showOnDisplay(irms, watts);
    sendToSheet(vrmsRaw, irms, watts);
  }
}