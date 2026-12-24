# Smart Machine Health Monitor

An IoT project that monitors a machine's temperature and vibration, and logs the readings with alerts. The hardware is simulated in Wokwi.

## How it works
Sensors → ESP32 → Wi-Fi → MQTT broker (HiveMQ) → Python → CSV

1. The ESP32 reads temperature and acceleration.
2. It calculates vibration as |total acceleration − 9.8|, to remove gravity.
3. It publishes both values over MQTT.
4. A Python script subscribes, adds the time and an alert flag, and saves them.

## Components and wiring
| Part | Purpose | ESP32 pins |
|---|---|---|
| DHT22 | Temperature | GPIO 15 |
| MPU6050 | Vibration | SDA 21, SCL 22 |

## MQTT details
- Broker: `broker.hivemq.com`, port `1883`
- Topic: `mm44/machine/health`
- Message: `{"temp":24.00,"vibration":0.81}`

## Alert condition
Temperature > 50 °C **or** vibration > 3 m/s²

## Files
- `sketch.ino`: ESP32 code
- `diagram.json`: Wokwi wiring
- `libraries.txt`: Arduino libraries
- `subscriber.py`: receives and logs data
- `readings.csv`: sample log (time, temp, vibration, alert)

## How to run
1. Start the [Wokwi simulation](https://wokwi.com/projects/484200271440520193).
2. Install the library: `pip install paho-mqtt`
3. Run: `python subscriber.py`

## Limitations
- Simulated, not tested on real hardware.
- Alert limits are test values.
- The broker is public, so it isn't suitable for private data.
