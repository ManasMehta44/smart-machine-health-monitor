#include <DHT.h>
#include <WiFi.h>                 // built in, nothing to install
#include <Wire.h>               // I2C
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <PubSubClient.h>
WiFiClient net;              // the internet connection
PubSubClient mqtt(net);      // MQTT uses that connection

DHT dht(15, DHT22);
Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  dht.begin();
  Wire.begin(21, 22);           // SDA = 21, SCL = 22
  if (!mpu.begin()) {           // looks for the sensor at 0x68
    Serial.println("MPU6050 not found");
    while (true) delay(10);     // stop here
  }
  WiFi.begin("Wokwi-GUEST", "", 6);       // network name, password, channel
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 60000) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(" WiFi failed, restarting...");
    ESP.restart();
  }
Serial.println(" WiFi connected!");
mqtt.setServer("broker.hivemq.com", 1883);  // broker address and port
}

void loop() {
  float t = dht.readTemperature();

  sensors_event_t a, g, temp;   // boxes for the readings
  mpu.getEvent(&a, &g, &temp);  // fill the boxes

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print("  X: ");
  Serial.print(a.acceleration.x);
  Serial.print("  Y: ");
  Serial.print(a.acceleration.y);
  Serial.print("  Z: ");
  Serial.println(a.acceleration.z);
float total = sqrt(a.acceleration.x * a.acceleration.x +
                   a.acceleration.y * a.acceleration.y +
                   a.acceleration.z * a.acceleration.z);
float vibration = fabs(total - 9.8);   // fabs drops the minus sign

Serial.print("Vibration: ");
Serial.println(vibration);
if (t > 50 || vibration > 3) {
  Serial.println("ALERT: check the machine!");
} else {
  Serial.println("Status: normal");
}
if (!mqtt.connected()) mqtt.connect("mm44-machine-7319"); // connect with a unique name
mqtt.loop();                                              // keep the connection alive
String msg = "{\"temp\":" + String(t) + ",\"vibration\":" + String(vibration) + "}";
if (mqtt.publish("mm44/machine/health", msg.c_str())) {
  Serial.println("Sent: " + msg);
}
  delay(2000);
}