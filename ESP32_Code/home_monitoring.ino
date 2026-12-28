#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <math.h>

// ---------- Wi-Fi and MQTT ----------
const char* ssid = "Redmi 13C";
const char* password = "12345678";
const char* mqtt_server = "10.124.115.179"; // Windows IPv4

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ---------- Pin definitions ----------
#define DHT_PIN     4
#define DHT_TYPE    DHT11
#define PIR_PIN     5
#define LDR_PIN     6
#define RAIN_PIN    7
#define LED_PIN     16
#define SWITCH_PIN  17

DHT dht(DHT_PIN, DHT_TYPE);

// ---------- MQTT topics ----------
const char* SENSOR_TOPIC = "home/sensors";
const char* LED_SET_TOPIC = "home/led/set";
const char* LED_STATE_TOPIC = "home/led/state";

// The physical switch is a master enable.
// Remote LED commands work only while the switch is ON.
bool remoteLedOn = true;
bool lastSwitchOn = false;

unsigned long lastPublish = 0;
unsigned long lastWiFiCheck = 0;

void publishLedState(bool switchOn) {
  bool ledOn = switchOn && remoteLedOn;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  if (mqtt.connected()) {
    mqtt.publish(LED_STATE_TOPIC, ledOn ? "ON" : "OFF", true);
  }
}

void mqttCallback(char* topic, byte* payload,
                  unsigned int length) {
  if (strcmp(topic, LED_SET_TOPIC) != 0) return;

  String command;
  for (unsigned int i = 0; i < length; i++) {
    command += (char)payload[i];
  }
  command.trim();
  command.toUpperCase();

  if (command == "ON") {
    remoteLedOn = true;
  } else if (command == "OFF") {
    remoteLedOn = false;
  } else {
    Serial.println("Unknown LED command");
    return;
  }

  bool switchOn = (digitalRead(SWITCH_PIN) == LOW);
  publishLedState(switchOn);

  Serial.print("Received LED command: ");
  Serial.println(command);
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");

    String clientId = "ESP32S3-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientId.c_str())) {
      Serial.println("connected");

      mqtt.subscribe(LED_SET_TOPIC);

      bool switchOn = (digitalRead(SWITCH_PIN) == LOW);
      publishLedState(switchOn);
    } else {
      Serial.print("failed, state=");
      Serial.println(mqtt.state());
      delay(3000);
    }
  }
}

void publishSensors() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int motion = digitalRead(PIR_PIN);
  int lightRaw = analogRead(LDR_PIN);
  int rainRaw = analogRead(RAIN_PIN);

  bool switchOn = (digitalRead(SWITCH_PIN) == LOW);
  bool ledOn = switchOn && remoteLedOn;

  char payload[220];

  // JSON null is used when DHT readings are invalid.
  char tempText[16];
  char humidityText[16];

  if (isnan(temperature)) {
    strcpy(tempText, "null");
  } else {
    snprintf(tempText, sizeof(tempText), "%.1f", temperature);
  }

  if (isnan(humidity)) {
    strcpy(humidityText, "null");
  } else {
    snprintf(humidityText, sizeof(humidityText), "%.1f", humidity);
  }

  snprintf(payload, sizeof(payload),
    "{\"temperature\":%s,\"humidity\":%s,"
    "\"motion\":%d,\"light_raw\":%d,\"rain_raw\":%d,"
    "\"switch_on\":%s,\"led_on\":%s}",
    tempText, humidityText, motion, lightRaw, rainRaw,
    switchOn ? "true" : "false",
    ledOn ? "true" : "false");

  if (mqtt.publish(SENSOR_TOPIC, payload)) {
    Serial.print("Published: ");
    Serial.println(payload);
  } else {
    Serial.println("Sensor publish failed");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(SWITCH_PIN, INPUT_PULLUP);

  analogReadResolution(12);

  digitalWrite(LED_PIN, LOW);
  dht.begin();

  lastSwitchOn = (digitalRead(SWITCH_PIN) == LOW);

  connectWiFi();

  mqtt.setServer(mqtt_server, 1883);
  mqtt.setCallback(mqttCallback);

  // Allow enough space for the JSON sensor message.
  mqtt.setBufferSize(384);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWiFiCheck >= 5000) {
      lastWiFiCheck = millis();
      connectWiFi();
    }
    return;
  }

  if (!mqtt.connected()) {
    reconnectMQTT();
  }
  mqtt.loop();

  // Physical switch OFF always disables the LED.
  bool switchOn = (digitalRead(SWITCH_PIN) == LOW);

  if (switchOn != lastSwitchOn) {
    lastSwitchOn = switchOn;
    publishLedState(switchOn);
  } else {
    digitalWrite(LED_PIN,
      (switchOn && remoteLedOn) ? HIGH : LOW);
  }

  if (millis() - lastPublish >= 3000) {
    lastPublish = millis();
    publishSensors();
  }
}
