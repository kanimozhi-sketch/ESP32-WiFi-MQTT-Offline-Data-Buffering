#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22
#define BUTTON_PIN 32

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.emqx.io";
const char* topic = "upstartinterns/task03/kanimozhi";

DHT dht(DHTPIN, DHTTYPE);

WiFiClient espClient;
PubSubClient client(espClient);

// Offline reading buffer
String buffer[20];
int bufferCount = 0;

unsigned long lastReading = 0;
unsigned long lastReconnect = 0;

// Offline testing variables
bool testOffline = false;
bool buttonWasPressed = false;
unsigned long offlineStarted = 0;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.begin();

  WiFi.begin(ssid, password, 6);

  client.setServer(mqtt_server, 1883);

  Serial.println("Connecting to WiFi...");
}

// MQTT and WiFi reconnection
void reconnect() {

  if (testOffline) {
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Reconnecting WiFi...");
    WiFi.begin(ssid, password, 6);
    return;
  }

  if (!client.connected()) {
    Serial.println("Connecting to MQTT...");

    if (client.connect("ESP32_Kanimozhi_Task03")) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.print("MQTT connection failed. State: ");
      Serial.println(client.state());
    }
  }
}

// Send stored readings
void publishBuffer() {

  while (client.connected() && bufferCount > 0) {

    if (client.publish(topic, buffer[0].c_str())) {

      Serial.print("Buffered data sent: ");
      Serial.println(buffer[0]);

      for (int i = 0; i < bufferCount - 1; i++) {
        buffer[i] = buffer[i + 1];
      }

      bufferCount--;

    } else {
      break;
    }
  }
}

void loop() {

  // Detect pushbutton press
  bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

  if (buttonPressed && !buttonWasPressed) {

    buttonWasPressed = true;

    if (!testOffline && WiFi.status() == WL_CONNECTED) {

      testOffline = true;
      offlineStarted = millis();

      Serial.println("TEST: WiFi disconnected!");
      WiFi.disconnect();
    }

  } else if (!buttonPressed) {
    buttonWasPressed = false;
  }

  // Restore WiFi after 12 seconds
  if (testOffline &&
      millis() - offlineStarted >= 12000) {

    testOffline = false;

    Serial.println("TEST: Restoring WiFi...");
    WiFi.begin(ssid, password, 6);
  }

  // Automatic reconnection
  if (!testOffline &&
      millis() - lastReconnect >= 5000) {

    lastReconnect = millis();

    reconnect();
  }

  client.loop();

  // Read sensor every 3 seconds
  if (millis() - lastReading >= 3000) {

    lastReading = millis();

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (!isnan(temperature) && !isnan(humidity)) {

      String data = "{\"temperature\":" +
                    String(temperature) +
                    ",\"humidity\":" +
                    String(humidity) + "}";

      Serial.println("Sensor: " + data);

      // Publish or buffer readings
      if (client.connected() && !testOffline) {

        if (bufferCount > 0) {
          publishBuffer();
        }

        if (bufferCount == 0) {

          if (client.publish(topic, data.c_str())) {
            Serial.println("MQTT: Data Published!");
          } else if (bufferCount < 20) {
            buffer[bufferCount++] = data;
            Serial.println("Data buffered!");
          }

        } else if (bufferCount < 20) {

          buffer[bufferCount++] = data;
          Serial.println("New reading added to buffer!");
        }

      } else {

        if (bufferCount < 20) {
          buffer[bufferCount++] = data;
          Serial.println("Offline: Data buffered!");
        } else {
          Serial.println("Buffer full!");
        }
      }
    }
  }
}
