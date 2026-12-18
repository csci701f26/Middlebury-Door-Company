#include <Arduino.h>
#include "accelerometer.h"
#include "motorController.h"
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
const int mqtt_port = 1883;
bool doorFacts;

bool openDoor(long steps, long speed);
void publishMessage(char *topic, char *message);

WiFiClient WiFiCli;
void callback(char *topic, byte *payload, unsigned int length)
{
  // handle message arrived
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  publishMessage("esp/output", "Message received");

  char message[length + 1];
  memcpy(message, payload, length);
  message[length] = '\0';

  int parameters[1024];
  std::string s;
  std::stringstream ss(message);

  int c = 0;
  while (std::getline(ss, s, ' '))
  {
    try
    {
      if (!isdigit(s[0]))
      {
        throw 1;
      }
      parameters[c] = std::stoi(s);
    }
    catch (int errnum)
    {
      Serial.println("Please pass parameters in the correct format: motor steps motor speed");
      publishMessage("esp/output", "Please pass parameters in the correct format: motor steps motor speed");
      openDoor(parameters[0], parameters[1]);
      break;
    }

    Serial.println(parameters[c]);
    c++;
    // 4200, 1200
    publishMessage("esp/output", "Calling open door function");
    Serial.println("got it on my end!");
    openDoor(parameters[0], parameters[1]);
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
  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.println("WiFi connected");
  publishMessage("esp/output", "WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Connect to MQTT broker
  // client.setServer(mqtt_broker, mqtt_port);
  // client.setCallback(callback);
  Serial.println("Connecting to MQTT broker");
  if (client.connect("espClient", MQTT_USER, MQTT_PASS))
  {
    Serial.println(client.state());
    delay(500);
    client.subscribe("esp/topic");
    publishMessage("esp/output", "Subscribed to topic");
    Serial.print("Subscribed to topic: ");
    Serial.println(topic);
  }

  Serial.begin(115200);
  Serial.println("hi");

  if (!init_ACC())
  {
    Serial.println("LIS3DH not found, check wiring");
    delay(10);
  }

  if (!init_motor())
  {
    Serial.println("Motor setup failed");
    delay(10);
  }

  motorEnable(true);
}

void publishMessage(char *topic, char *message)
{
  client.publish(topic, message);
}

bool openDoor(long steps, long speed)
{
  publishMessage("esp/output", "Opening door");
  motorEnable(true);
  setMotorSpeed(speed);
  // with box 16 inches below door handle fulcrum, need 16.9 cord inches
  // pulled down, 11.2 inches of cord pulled up, so 5.7 inches of cord movement
  // 1200 steps per revolution
  publishMessage("esp/output", "moving motor\n");
  // motorMoveTo(-2000);
  motorRunForward();
  delay(2000);
  motorStop();
  delay(2000);

  uint32_t t0 = millis();
  while (motorPosition() != steps && millis() - t0 < 10000)
  {
    client.loop();
    delay(5);
  }

  delay(2000); // wait for motor movement
  publishMessage("esp/output", "wait for 30/movement\n");
  // get the average acceleration (accounts for general jittery stuff)
  float bx = 0, by = 0, bz = 0;
  float x, y, z;
  for (int i = 0; i < 10; i++)
  {
    read_ACC(x, y, z);
    bx += x;
    by += y;
    bz += z;
    delay(20);
  }
  bx /= 10;
  by /= 10;
  bz /= 10;

  bool moved = false;
  uint32_t start = millis();
  while (millis() - start < 30000)
  {
    client.loop();
    read_ACC(x, y, z);
    float change = sqrtf((x - bx) * (x - bx) + (y - by) * (y - by) + (z - bz) * (z - bz));
    if (change > 1.0f)
    {
      moved = true;
      break;
    }
    delay(20);
  }
  publishMessage("esp/output", "closing door\n");
  motorMoveTo(0);
  uint32_t t1 = millis();
  while (motorPosition() != 0 && millis() - t1 < 10000)
  {
    client.loop();
    delay(5);
  }
  return moved;
}

void loop()
{
  // Server stuff
  client.loop();
  // io.run();

  /*
    check for commands about state:
    idle -> nothing
    unlocking -> run motor for x time, move to open
    open -> wait for time, also check acc?
    locking -> run motor for x time, move to idle
*/

  // doorFacts = openDoor(3600, 1200);
  // while (true)
  //   ;
}
// esp32
// M1ddD00rs
// MQTT broker running at 73.17.42.163:1883
