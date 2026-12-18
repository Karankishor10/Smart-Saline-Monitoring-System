#include "HX711.h"
#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ESP32 pins
#define DT 4
#define SCK 5
#define BUZZER 18
#define LED 2

// Saline monitoring
HX711 scale;
WebServer server(80);

float calibrationFactor = -7050.0;
float lowLevelLimit = 100.0;

void handleRoot() {
  float weight = scale.get_units(5);

  String status = (weight < lowLevelLimit)
                    ? "LOW LEVEL"
                    : "NORMAL";

  String page = "<html><head><meta http-equiv='refresh' content='3'>";
  page += "<h1>Smart Saline Monitoring</h1>";
  page += "<h2>Saline Weight: " + String(weight, 1) + " g</h2>";
  page += "<h2>Status: " + status + "</h2>";
  page += "</head></html>";

  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  scale.begin(DT, SCK);
  scale.set_scale(calibrationFactor);
  scale.tare();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  if (scale.is_ready()) {
    float weight = scale.get_units(5);

    Serial.print("Saline Weight: ");
    Serial.print(weight);
    Serial.println(" g");

    if (weight < lowLevelLimit) {
      digitalWrite(BUZZER, HIGH);
      digitalWrite(LED, HIGH);
    } else {
      digitalWrite(BUZZER, LOW);
      digitalWrite(LED, LOW);
    }
  }

  delay(1000);
}
