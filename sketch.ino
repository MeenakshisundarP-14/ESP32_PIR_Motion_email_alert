#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// Pin definitions (matches wiring: OUT -> GPIO 14 / D14, optional LED -> GPIO 2 / D2)
const int PIR_PIN = 14;
const int LED_PIN = 2;

// Wokwi virtual Wi-Fi (swap to your router credentials on physical hardware)
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
const int WIFI_CHANNEL = 6;

// LIVE credentials for testing only — replace with placeholders before publishing!
const char* SCRIPT_URL = "";
const char* ALERT_TOKEN = "";
const char* DEVICE_NAME = "ESP32-Lab-Monitor";

// 30s cooldown prevents inbox spam; use WARMUP_MS = 30000-60000 on real HC-SR501 hardware
const unsigned long COOLDOWN_MS = 30000;
const unsigned long WARMUP_MS = 2000;

int lastMotionState = LOW;
unsigned long lastAlertTime = 0;
bool firstAlertSent = false;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS, WIFI_CHANNEL);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void sendEmailAlert() {
  connectWiFi();

  WiFiClientSecure client;
  client.setInsecure(); // Prototyping shortcut; pin root CA cert in production

  HTTPClient http;
  String requestUrl = String(SCRIPT_URL) +
                      "?token=" + String(ALERT_TOKEN) +
                      "&device=" + String(DEVICE_NAME) +
                      "&event=motion_detected";

  Serial.println("Sending alert trigger...");

  if (http.begin(client, requestUrl)) {
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.setTimeout(15000);

    int httpCode = http.GET();
    Serial.print("HTTP Status: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      Serial.print("Server Response: ");
      Serial.println(http.getString());
    } else {
      Serial.print("Request failed: ");
      Serial.println(http.errorToString(httpCode));
    }

    http.end();
  } else {
    Serial.println("Unable to initiate HTTPS connection.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  connectWiFi();
  Serial.println("Calibrating PIR sensor...");
  delay(WARMUP_MS);
  Serial.println("System armed. Monitoring for motion...");
}

void loop() {
  int motionState = digitalRead(PIR_PIN);

  if (motionState == HIGH) {
    digitalWrite(LED_PIN, HIGH);

    if (lastMotionState == LOW) {
      unsigned long now = millis();
      bool cooldownElapsed = !firstAlertSent || (now - lastAlertTime >= COOLDOWN_MS);

      if (cooldownElapsed) {
        Serial.println("Motion detected!");
        sendEmailAlert();
        lastAlertTime = millis();
        firstAlertSent = true;
      } else {
        unsigned long waitSec = (COOLDOWN_MS - (now - lastAlertTime)) / 1000;
        Serial.print("Motion ignored (cooldown active: ");
        Serial.print(waitSec);
        Serial.println("s left).");
      }
    }
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  lastMotionState = motionState;
  delay(100);
}