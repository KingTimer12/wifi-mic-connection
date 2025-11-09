#include <Arduino.h>
#ifdef ESP32
#include <AsyncTCP.h>
#include <WiFi.h>

#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#endif
#include <ESPAsyncWebServer.h>

#define LED_GREEN_PIN 21
#define LED_YELLOW_PIN 19

#define WIFI_SSID "Esp32"
#define WIFI_PASSWORD "modelo12"
#define WIFI_CHANNEL 6

AsyncWebServer server(80);

bool ledState = false;

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wifi Connected");
  Serial.println(WiFi.status());
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);

  server.on("/leg/on", HTTP_POST, [](AsyncWebServerRequest *request) {
    ledState = true;
    request->send(200, "application/json", "{ \"message\": \"Led toggled!\" }");
  });
  server.on("/leg/off", HTTP_POST, [](AsyncWebServerRequest *request) {
    ledState = false;
    request->send(200, "application/json", "{ \"message\": \"Led toggled!\" }");
  });

  server.begin();
}

// not needed
void loop() {
  if (ledState) {
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_YELLOW_PIN, LOW);
  } else {
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, HIGH);
  }
}
