#include <Arduino.h>
#include "accelerometer.h"
// #include "motorController.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <bits/stdc++.h>
#include <string.h>
// #include "WiFiClientSecure.h"
#include "config.h"

// #define ACCEL_X_THRESHOLD 2.0f
// #define LED_PIN 13

// const char *ssid = "Middlebury-IoT";
// const char *password = "bumbler10lachsa";
// Mac password: verse72overmore

// MQTT Broker
const char *mqtt_broker = "73.17.42.163";
const char *topic = "esp/topic";
const char *mqtt_username = "esp32";
const char *mqtt_password = "M1ddD00rs";
const int mqtt_port = 1883;

WiFiClient WiFiCli;
void callback(char* topic, byte* payload, unsigned int length) {
  // handle message arrived
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  
  char message[length + 1];
  memcpy(message, payload, length);
  message[length] = '\0';

  int parameters[1024];
  std::string s;
  std::stringstream ss(message);

  int c = 0;
  while (std::getline(ss, s, ' ')) {
    try {
      if (!isdigit(s[0])) {
        throw 1;
      }
      parameters[c] = std::stoi(s);
    }
    catch (int errnum) {
      Serial.println("Please pass parameters in the correct format: motor steps, motor speed");
      break;
    }

    Serial.println(parameters[c]);
    c++;
    // Here you could call the function to the motor and pass it parameters[0] and parameters[1] for steps and speed respectively
  }
}

PubSubClient client(mqtt_broker, mqtt_port, callback, WiFiCli);

void setup()
{
  Serial.begin(115200);
  // pinMode(LED_PIN, OUTPUT);
  Serial.println("ESP on");

  esp_reset_reason_t reason = esp_reset_reason();

  Serial.print("Reset reason: ");
  Serial.println((int)reason);

  // Connect to WiFi access point.
  Serial.println(); Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.println("WiFi connected");
  Serial.println("IP address: "); Serial.println(WiFi.localIP());

  // Connect to MQTT broker
  // client.setServer(mqtt_broker, mqtt_port);
  // client.setCallback(callback);
  Serial.println("Connecting to MQTT broker");
  if (client.connect("espClient", mqtt_username, mqtt_password)) {
    Serial.println(client.state());
    delay(500);
    client.subscribe("esp/topic");
    Serial.print("Subscribed to topic: ");
    Serial.println(topic);
  }
}

void loop()
{
  // Server stuff
  client.loop();
  // io.run();
}


//esp32
//M1ddD00rs
//MQTT broker running at 73.17.42.163:1883