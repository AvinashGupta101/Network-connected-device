#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "avinash/task3/data";

WiFiClient espClient;
PubSubClient client(espClient);

String savedData[10];
int savedCount = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  client.setServer(mqtt_server, mqtt_port);
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("trying to connect mqtt...");
    if (client.connect("ESP32-Avinash")) {
      Serial.println("mqtt connected");
    } else {
      delay(2000);
    }
  }
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("wifi not connected, trying...");
    WiFi.begin(ssid, password);
    delay(2000);
    return;
  }

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  String data = "Temp: " + String(temp) + " Hum: " + String(hum);
  Serial.println(data);

  if (client.connected()) {
    if (savedCount > 0) {
      Serial.println("sending saved data...");
      for (int i = 0; i < savedCount; i++) {
        client.publish(topic, savedData[i].c_str());
      }
      savedCount = 0;
      Serial.println("saved data sent");
    }
    client.publish(topic, data.c_str());
    Serial.println("data sent to mqtt");
  } else {
    if (savedCount < 10) {
      savedData[savedCount] = data;
      savedCount++;
      Serial.println("offline, saved");
    }
  }

  delay(5000);
}
