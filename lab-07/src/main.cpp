#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "DHTesp.h"
#include <LiquidCrystal_I2C.h>

// Chọn chế độ gửi HTTP (tương tự Bài 5):
// 1: HTTP GET url-encoded (https://postman-echo.com/get)
// 2: HTTP POST url-encoded (https://postman-echo.com/post)
// 3: HTTP POST JSON (https://postman-echo.com/post)
#define HTTP_MODE 3

#define DHT_PIN 15
#define PIR_SENSOR 12
#define LED_PIN 32

const char* ssid = "Wokwi-GUEST";
const char* password = "";

DHTesp dhtSensor;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Biến lưu dữ liệu cảm biến dùng chung giữa Task 2 và Task 3
float t = 0.0;
float h = 0.0;
int motion = LOW;

//Task 1: blink LED
void TaskBlink( void *pvParameters );
//Task 2: Read data from sensors
void TaskSensorRead( void *pvParameters );
//Task 3: Send data to server
void TaskSendingData(void *pvParameters);

SemaphoreHandle_t dataMutex;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_SENSOR, INPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  Serial.println("Multi-tasking with FreeRTOS ...");

  // Khởi tạo LCD và DHT22
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  // Kết nối Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected!");

  // Tạo Mutex trước khi khởi tạo các task
  dataMutex = xSemaphoreCreateMutex();

    //TODO: Create the task 1 to run TaskBlink
  xTaskCreate(
    TaskBlink,      // Hàm thực thi task
    "Blink LED",    // Tên task (dùng để debug)
    2048,           // Kích thước stack (bytes)
    NULL,           // Tham số truyền vào
    1,              // Độ ưu tiên
    NULL            // Task handle
  );

  //TODO: Create the task 2 to run TaskSensorRea
  xTaskCreate(
    TaskSensorRead,
    "Sensor Read",
    4096,
    NULL,
    1,
    NULL
  );
  
  //TODO: Create task 3 to run TaskSendingData
  // Stack 8192 bytes để đủ bộ nhớ cho HTTPClient + HTTPS (TLS)
  xTaskCreate(
    TaskSendingData,
    "Sending Data",
    8192,
    NULL,
    1,
    NULL
  );
}

//The function for Task 1
void TaskBlink(void *pvParameters) {
  for (;;) { // Vòng lặp vô hạn của FreeRTOS task
    digitalWrite(LED_PIN, HIGH);
    vTaskDelay(500 / portTICK_PERIOD_MS);
    digitalWrite(LED_PIN, LOW);
    vTaskDelay(500 / portTICK_PERIOD_MS);
    Serial.println("[Task 1] LED is blinking ...");
  }
}

//The function for Task 2
void TaskSensorRead(void *pvParameters) {
  for (;;) {
    TempAndHumidity data = dhtSensor.getTempAndHumidity();
    int pir_value = digitalRead(PIR_SENSOR);

    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("[Task 2] DHT22 Read Error");
    } else {
      // Cập nhật biến dùng chung an toàn với Mutex
      if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
        t = data.temperature;
        h = data.humidity;
        motion = pir_value;
        xSemaphoreGive(dataMutex);
      }

      char line0[17];
      char line1[17];
      snprintf(line0, sizeof(line0), "Temp: %.2fC    ", data.temperature);
      snprintf(line1, sizeof(line1), "Humidity: %.2f%% ", data.humidity);

      lcd.setCursor(0, 0);
      lcd.print(line0);
      lcd.setCursor(0, 1);
      lcd.print(line1);

      Serial.println("[Task 2] " + String(line0));
      Serial.println("[Task 2] " + String(line1));
      Serial.println(pir_value == HIGH ? "[Task 2] Motion detected!" : "[Task 2] No motion");
    }

    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}

//The function for Task 3
void TaskSendingData(void *pvParameters) {
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      float tempCopy = 0.0;
      float humidCopy = 0.0;
      int motionCopy = LOW;

      // Đọc bản sao dữ liệu cảm biến từ biến dùng chung
      if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
        tempCopy = t;
        humidCopy = h;
        motionCopy = motion;
        xSemaphoreGive(dataMutex);
      }

      HTTPClient http;
      int httpResponseCode = -1;

#if HTTP_MODE == 1
      // Cách 1: HTTP GET url-encoded
      String url = "https://postman-echo.com/get?temperature=" + String(tempCopy, 2) +
                   "&humidity=" + String(humidCopy, 2) +
                   "&motion=" + String(motionCopy);
      Serial.println("[Task 3] GET: " + url);
      http.begin(url);
      httpResponseCode = http.GET();

#elif HTTP_MODE == 2
      // Cách 2: HTTP POST url-encoded
      String data = "temperature=" + String(tempCopy, 2) +
                    "&humidity=" + String(humidCopy, 2) +
                    "&motion=" + String(motionCopy);
      Serial.println("[Task 3] POST (url-encoded): " + data);
      http.begin("https://postman-echo.com/post");
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");
      httpResponseCode = http.POST(data);

#elif HTTP_MODE == 3
      // Cách 3: HTTP POST JSON
      String data = "{\"temperature\":" + String(tempCopy, 2) +
                    ",\"humidity\":" + String(humidCopy, 2) +
                    ",\"motion\":" + String(motionCopy) + "}";
      Serial.println("[Task 3] POST (JSON): " + data);
      http.begin("http://postman-echo.com/post");
      http.addHeader("Content-Type", "application/json");
      httpResponseCode = http.POST(data);
#endif

      if (httpResponseCode > 0) {
        Serial.print("[Task 3] HTTP Response code: ");
        Serial.println(httpResponseCode);
        Serial.println(http.getString());
      } else {
        Serial.print("[Task 3] Error code: ");
        Serial.println(httpResponseCode);
      }
      http.end();
    } else {
      Serial.println("[Task 3] WiFi Disconnected");
    }

    vTaskDelay(3000 / portTICK_PERIOD_MS);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
}
