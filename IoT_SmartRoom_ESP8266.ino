#define BLYNK_TEMPLATE_ID "TMPL6ZtjqNxl9"
#define BLYNK_TEMPLATE_NAME "Room IoT"
#define BLYNK_AUTH_TOKEN "boOKied1zflIJzfI7TJ5wq3M2Wf4O6jx"
#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>

char ssid[] = "Rabiei";
char pass[] = "MaminSadra9916";

Adafruit_AHTX0 aht;
BlynkTimer timer;

bool sensorFound = false;
bool blynkConnected = false;

const uint8_t RELAY_PINS[3] = { D0, D3, D4 };
const uint8_t TOUCH_PINS[3] = { D5, D6, D7 };
const uint8_t VIRTUAL_PINS[3] = { V2, V3, V4 };

#define FAN_RELAY_PIN D8
float targetTemp = 30.0;
bool fanState = false;

bool relayState[3] = { false, false, false };
uint32_t lastTouchMillis[3] = { 0, 0, 0 };
const uint16_t debounceDelay = 300;

void updateRelayHardware(uint8_t i) {
  digitalWrite(RELAY_PINS[i], !relayState[i]); // Active-LOW
  if (blynkConnected)
    Blynk.virtualWrite(VIRTUAL_PINS[i], relayState[i]);
}

void checkTouchInputs() {
  for (uint8_t i = 0; i < 3; i++) {
    bool touched = digitalRead(TOUCH_PINS[i]) == HIGH;
    if (touched && (millis() - lastTouchMillis[i]) > debounceDelay) {
      relayState[i] = !relayState[i];
      updateRelayHardware(i);
      lastTouchMillis[i] = millis();
    }
  }
}

void controlFan(float temp) {
  if (temp >= targetTemp) {
    digitalWrite(FAN_RELAY_PIN, LOW);
    if (!fanState) {
      fanState = true;
      if (blynkConnected) {
        Blynk.virtualWrite(V6, 255);
        Blynk.logEvent("fan_on", "Fan turned ON due to high temperature!");
      }
    }
  } else {
    digitalWrite(FAN_RELAY_PIN, HIGH);
    if (fanState) {
      fanState = false;
      if (blynkConnected)
        Blynk.virtualWrite(V6, 0);
    }
  }
}

void sendSensor() {
  if (!sensorFound) return;

  sensors_event_t humidity, temperature;
  aht.getEvent(&humidity, &temperature);
  float temp = temperature.temperature;

  if (blynkConnected) {
    Blynk.virtualWrite(V0, temp);
    Blynk.virtualWrite(V1, humidity.relative_humidity);
  }

  controlFan(temp);
}

// کنترل دستی از Blynk
BLYNK_WRITE(V2) { relayState[0] = param.asInt(); updateRelayHardware(0); }
BLYNK_WRITE(V3) { relayState[1] = param.asInt(); updateRelayHardware(1); }
BLYNK_WRITE(V4) { relayState[2] = param.asInt(); updateRelayHardware(2); }
BLYNK_WRITE(V5) { targetTemp = param.asFloat(); }

void tryConnectWiFi() {
  static unsigned long lastAttempt = 0;
  if (millis() - lastAttempt > 5000 && WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    lastAttempt = millis();
  }
}

void tryConnectBlynk() {
  static unsigned long lastAttempt = 0;
  if (millis() - lastAttempt > 5000 && !blynkConnected && WiFi.status() == WL_CONNECTED) {
    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect(3000);  // تلاش تا ۳ ثانیه
    blynkConnected = Blynk.connected();
    lastAttempt = millis();
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1);

  for (uint8_t i = 0; i < 3; i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    digitalWrite(RELAY_PINS[i], HIGH);
    pinMode(TOUCH_PINS[i], INPUT);
  }

  pinMode(FAN_RELAY_PIN, OUTPUT);
  digitalWrite(FAN_RELAY_PIN, HIGH);

  sensorFound = aht.begin();
  if (!sensorFound) Serial.println("⚠️ AHT10 not found!");

  tryConnectWiFi();
  tryConnectBlynk();

  for (uint8_t i = 0; i < 3; i++) {
    updateRelayHardware(i);
  }

  timer.setInterval(2000L, sendSensor);
}

void loop() {
  checkTouchInputs();

  if (WiFi.status() != WL_CONNECTED) tryConnectWiFi();
  if (!blynkConnected && WiFi.status() == WL_CONNECTED) tryConnectBlynk();

  if (blynkConnected) Blynk.run();
  timer.run();
}
