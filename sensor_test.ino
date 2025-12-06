/*
 * Sensor Test - Debug Code
 * 
 * Use this to test each sensor individually
 * Upload this sketch to verify hardware connections
 * 
 * Author: Agus Alit
 * Date: December 2024
 */

#include <DHT.h>

// Pin definitions
#define DHT22_PIN 4
#define DHT11_PIN 5
#define TRIG_PIN 13
#define ECHO_PIN 12
#define LED1_PIN 14
#define LED2_PIN 27

DHT dht22(DHT22_PIN, DHT22);
DHT dht11(DHT11_PIN, DHT11);

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("\n========================================");
  Serial.println("ESP32 Sensor Test - Debug Mode");
  Serial.println("========================================\n");
  
  // Initialize sensors
  dht22.begin();
  dht11.begin();
  
  // Setup pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  Serial.println("Testing LEDs...");
  digitalWrite(LED1_PIN, HIGH);
  delay(500);
  digitalWrite(LED1_PIN, LOW);
  Serial.println("LED1: OK");
  
  digitalWrite(LED2_PIN, HIGH);
  delay(500);
  digitalWrite(LED2_PIN, LOW);
  Serial.println("LED2: OK");
  
  Serial.println("\nStarting sensor readings...\n");
}

void loop() {
  Serial.println("--- Sensor Test ---");
  
  // Test DHT22
  float temp22 = dht22.readTemperature();
  float hum22 = dht22.readHumidity();
  
  Serial.print("DHT22: ");
  if (!isnan(temp22) && !isnan(hum22)) {
    Serial.print("Temp=");
    Serial.print(temp22);
    Serial.print("°C, Hum=");
    Serial.print(hum22);
    Serial.println("%");
  } else {
    Serial.println("ERROR - Check wiring!");
  }
  
  // Test DHT11
  float temp11 = dht11.readTemperature();
  float hum11 = dht11.readHumidity();
  
  Serial.print("DHT11: ");
  if (!isnan(temp11) && !isnan(hum11)) {
    Serial.print("Temp=");
    Serial.print(temp11);
    Serial.print("°C, Hum=");
    Serial.print(hum11);
    Serial.println("%");
  } else {
    Serial.println("ERROR - Check wiring!");
  }
  
  // Test HC-SR04
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  long distance = duration * 0.034 / 2;
  
  Serial.print("HC-SR04: ");
  if (distance > 0 && distance < 400) {
    Serial.print("Distance=");
    Serial.print(distance);
    Serial.println(" cm");
  } else {
    Serial.println("ERROR or Out of range!");
  }
  
  Serial.println("-------------------\n");
  delay(3000);
}