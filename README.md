# Smart Machine Health Monitor

Monitors a machine's temperature and vibration (simulated in Wokwi).

**Flow:** Sensors → ESP32 → Wi-Fi → MQTT (HiveMQ) → Python → CSV

## Parts
- ESP32, DHT22 (temperature), MPU6050 (vibration)
- `sketch.ino`: reads sensors and publishes data
- `subscriber.py`: receives data and logs it with alerts

## Alert limits (test values)
Temperature > 50 °C or vibration > 3 m/s²

## How to run
1. Start the simulation in Wokwi
2. `pip install paho-mqtt`
3. `python subscriber.py`

Wokwi project: https://wokwi.com/projects/484200271440520193