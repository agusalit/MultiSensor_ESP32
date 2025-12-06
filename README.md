# ESP32 Multi-Sensor IoT System

IoT project using ESP32 with DHT11, DHT22, HC-SR04 sensors and Thinger.io cloud platform.

## Hardware

- ESP32 Development Board
- DHT11 Temperature & Humidity Sensor
- DHT22 Temperature & Humidity Sensor  
- HC-SR04 Ultrasonic Distance Sensor
- 2x LED
- 2x 220Ω Resistor

## Wiring

| Component | Pin | ESP32 GPIO |
|-----------|-----|------------|
| DHT11 DATA | OUT | GPIO 5 |
| DHT22 DATA | OUT | GPIO 4 |
| HC-SR04 TRIG | T | GPIO 13 |
| HC-SR04 ECHO | E | GPIO 12 |
| LED1 | + | GPIO 14 (via 220Ω) |
| LED2 | + | GPIO 27 (via 220Ω) |

## Installation

1. Install Arduino IDE
2. Install ESP32 board support
3. Install libraries:
   - ThingerESP32
   - DHT sensor library (Adafruit)
   - Adafruit Unified Sensor

## Setup

1. Create `credentials.h` file with your credentials:
```cpp
#define USERNAME "your_thinger_username"
#define DEVICE_ID "your_device_id"
#define DEVICE_CREDENTIAL "your_credential"
#define SSID "your_wifi_ssid"
#define PASSWORD "your_wifi_password"
```

2. Upload `esp32_multisensor_thinger.ino` to ESP32

3. Open Serial Monitor (115200 baud)

## Testing

Use `sensor_test.ino` to verify hardware connections before running main code.

## Features

- Real-time sensor monitoring
- Remote LED control via Thinger.io dashboard
- Error handling for sensor failures
- Combined sensor data endpoint

## Author

Agus Alit - December 2025

## License

MIT License