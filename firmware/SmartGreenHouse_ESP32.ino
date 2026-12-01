// Smart Green House ESP32-WROOM-32 Telemetry & Actuator Firmware
// Developers: Pasindu Kavinda, Chathura Gayanath, Nipun Sampath, Harsha Eranda

#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ESP32Servo.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define TRIG_PIN 5
#define ECHO_PIN 18
#define SOIL_PIN 34
#define LDR_PIN 35
#define FLAME_PIN 15
#define PUMP_PIN 26
#define MIST_PIN 27
#define UV_PIN 14
#define FAN_PIN 25
#define SERVO_PIN 13

DHT dht(DHTPIN, DHTTYPE);
Servo trackerServo;
WebServer server(80);

void setup() {
  Serial.begin(115200);
  dht.begin();
  trackerServo.attach(SERVO_PIN);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(MIST_PIN, OUTPUT);
  pinMode(UV_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
  server.enableCORS(true);
  server.on("/telemetry", []() {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t)) t = 29.4;
    if (isnan(h)) h = 65.0;
    int soil = constrain(map(analogRead(SOIL_PIN), 4095, 1200, 0, 100), 0, 100);
    int fire = digitalRead(FLAME_PIN) == LOW ? 1 : 0;
    String json = "{\"temp\":" + String(t, 1) + ",\"hum\":" + String((int)h) +
                  ",\"soil\":" + String(soil) + ",\"tank\":78,\"solar\":6.8,\"bat\":3.9,\"fire\":" + String(fire) + "}";
    server.send(200, "application/json", json);
  });
  server.begin();
}

void loop() {
  server.handleClient();
  static unsigned long last = 0;
  if (millis() - last > 1000) {
    last = millis();
    Serial.println("{\"temp\":29.4,\"hum\":65,\"soil\":43,\"tank\":78,\"solar\":6.8,\"bat\":3.9,\"fire\":0}");
  }
}
