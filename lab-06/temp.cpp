#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

#define DHT_PIN 15
#define PIR_SENSOR 12
#define LED_PIN 32

const char* ssid = "tungquan";
const char* password = "19042005";
const char* mqtt_server = "broker.emqx.io"; 

WiFiClient espClient; // Declare a WiFi Client
PubSubClient client(espClient);
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE 50
char msg[MSG_BUFFER_SIZE];
int value = 0;

// put function declarations here:
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.mode(WIFI_STA); // WiFi Station Mode
  WiFi.begin(ssid, password); // Start WiFi connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to Wifi...");
  }

  randomSeed(micros()); // Initialize random()
  Serial.println();
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP()); // Get IP address of the WiFi Station
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message from [");
  Serial.print(topic);
  Serial.println("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Reconnecting to MQTT Broker...");
    String randId = String(random(0xffff, HEX)); // Create a random client ID
    if (client.connect(randId.c_str())) {
      Serial.println("Reconnected!");
      // Once connected, publish an announcement...
      client.publish("outTopic", "hello world");
      // ... and resubscribe
      client.subscribe("inTopic");
    }
    else {
      Serial.print("Failed, rc = ");
      Serial.print(client.state());
      Serial.print(" . Try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (!client.connected()) reconnect();

  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 2000) {
    lastMsg = now;
    ++value;
    
  }
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}