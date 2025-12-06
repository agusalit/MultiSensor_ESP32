/*
 * ESP32 Multi-Sensor IoT System with Thinger.io
 * 
 * Hardware:
 * - ESP32 Development Board
 * - DHT11 (GPIO 5)
 * - DHT22 (GPIO 4)
 * - HC-SR04 Ultrasonic (TRIG: GPIO 13, ECHO: GPIO 12)
 * - LED1 (GPIO 14)
 * - LED2 (GPIO 27)
 * 
 * Author: Agus Alit
 * Date: December 2024
 */

#include <ThingerESP32.h>
#include <DHT.h>
#include "credentials.h"  // External credentials file

ThingerESP32 thing(USERNAME, DEVICE_ID, DEVICE_CREDENTIAL);

// Ultrasonic sensor pins
const int pingPin = 13;
const int echoPin = 12;

// LED pins
const int LED1_PIN = 14;
const int LED2_PIN = 27;

// DHT sensor configuration
#define DHT22_PIN 4
#define DHT11_PIN 5
#define DHT22_TYPE DHT22
#define DHT11_TYPE DHT11

DHT dht22(DHT22_PIN, DHT22_TYPE);
DHT dht11(DHT11_PIN, DHT11_TYPE);

void setup() {
  Serial.begin(115200);
  
  // Initialize LED pins
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  // Connect to WiFi
  thing.add_wifi(SSID, PASSWORD);
  
  // Initialize DHT sensors
  dht22.begin();
  dht11.begin();
  
  // LED Control Resources (Publisher)
  thing["led1"] << digitalPin(LED1_PIN);
  thing["led2"] << digitalPin(LED2_PIN);
  
  // Sensor Resources (Subscriber)
  thing["ultrasonic"] >> [](pson & out) {
    long duration, cm;
    pinMode(pingPin, OUTPUT);
    digitalWrite(pingPin, LOW);
    delayMicroseconds(2);
    digitalWrite(pingPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(pingPin, LOW);
    pinMode(echoPin, INPUT);
    duration = pulseIn(echoPin, HIGH);
    cm = microsecondsToCentimeters(duration);
    out = cm;
    Serial.print("Distance: ");
    Serial.print(cm);
    Serial.println(" cm");
  };
  
  thing["dht22_temperature"] >> [](pson & out) {
    float t = dht22.readTemperature();
    if (!isnan(t)) {
      out = t;
      Serial.print("DHT22 Temperature: ");
      Serial.print(t);
      Serial.println(" °C");
    } else {
      Serial.println("DHT22 Temperature read error!");
    }
  };
  
  thing["dht22_humidity"] >> [](pson & out) {
    float h = dht22.readHumidity();
    if (!isnan(h)) {
      out = h;
      Serial.print("DHT22 Humidity: ");
      Serial.print(h);
      Serial.println(" %");
    } else {
      Serial.println("DHT22 Humidity read error!");
    }
  };
  
  thing["dht11_temperature"] >> [](pson & out) {
    float t = dht11.readTemperature();
    if (!isnan(t)) {
      out = t;
      Serial.print("DHT11 Temperature: ");
      Serial.print(t);
      Serial.println(" °C");
    } else {
      Serial.println("DHT11 Temperature read error!");
    }
  };
  
  thing["dht11_humidity"] >> [](pson & out) {
    float h = dht11.readHumidity();
    if (!isnan(h)) {
      out = h;
      Serial.print("DHT11 Humidity: ");
      Serial.print(h);
      Serial.println(" %");
    } else {
      Serial.println("DHT11 Humidity read error!");
    }
  };
  
  thing["all_sensors"] >> [](pson & out) {
    // Ultrasonic
    long duration, cm;
    pinMode(pingPin, OUTPUT);
    digitalWrite(pingPin, LOW);
    delayMicroseconds(2);
    digitalWrite(pingPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(pingPin, LOW);
    pinMode(echoPin, INPUT);
    duration = pulseIn(echoPin, HIGH);
    cm = microsecondsToCentimeters(duration);
    
    // DHT sensors
    float dht22_temp = dht22.readTemperature();
    float dht22_hum = dht22.readHumidity();
    float dht11_temp = dht11.readTemperature();
    float dht11_hum = dht11.readHumidity();
    
    // Create JSON output
    out["distance"] = cm;
    out["dht22"]["temperature"] = dht22_temp;
    out["dht22"]["humidity"] = dht22_hum;
    out["dht11"]["temperature"] = dht11_temp;
    out["dht11"]["humidity"] = dht11_hum;
  };
  
  Serial.println("Setup complete!");
}

void loop() {
  thing.handle();
  delay(100);
}

long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}