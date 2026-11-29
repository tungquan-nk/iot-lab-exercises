#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

#define DHT_PIN 15
#define PIR_SENSOR 12
#define LED_PIN 32

DHTesp dhtSensor;
LiquidCrystal_I2C lcd(0x27, 16, 2); 

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.emqx.io"; 

WiFiClient espClient; // Declare a WiFi Client
PubSubClient client(espClient);
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE 50
char msg[MSG_BUFFER_SIZE];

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
  digitalWrite(LED_PIN, HIGH);
  Serial.print("Message from [");
  Serial.print(topic);
  Serial.print("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
  delay(300);
  digitalWrite(LED_PIN, LOW);
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT Broker...");
    String randId = "ESP32Client-" + String(random(0xffff), HEX); // Create a random client ID
    if (client.connect(randId.c_str())) {
      Serial.println("Connected!");
      client.subscribe("Lab-06");
    }
    else {
      Serial.print("Failed, rc = ");
      Serial.print(client.state());
      Serial.println(". Try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_SENSOR, INPUT);

  Serial.begin(115200);
  Serial.println("ESP32 collecting sensors data");

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("ESP32 collecting");
  lcd.setCursor(0, 1);
  lcd.print("data ...");
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg >= 2000) {
    lastMsg = now;
    TempAndHumidity data = dhtSensor.getTempAndHumidity();
    char line0[17];
    char line1[17];
    snprintf(line0, sizeof(line0), "Temp: %.2fC", data.temperature);
    snprintf(line1, sizeof(line1), "Humid: %.2f%%", data.humidity);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line0);
    lcd.setCursor(0, 1);
    lcd.print(line1);

    snprintf(msg, sizeof(msg), "Temp: %.2fC, Humidity: %.2f%%", data.temperature, data.humidity);
    Serial.print("Publish message: ");
    Serial.println(msg);
    client.publish("Lab-06", msg);
  }
  
  delay(10);
}
