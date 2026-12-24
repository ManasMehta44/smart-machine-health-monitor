import csv
import json
from datetime import datetime
import paho.mqtt.client as mqtt

TOPIC = "mm44/machine/health"
try:
    with open("readings.csv", "x", newline="") as f:
        csv.writer(f).writerow(["time", "temp", "vibration","alert"])
except FileExistsError:
    pass

def on_connect(client, userdata, flags, reason_code, properties):
    print("Connected:", reason_code)
    client.subscribe(TOPIC)

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    now = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

    alert = "YES" if data["temp"] > 50 or data["vibration"] > 3 else "NO"

    with open("readings.csv", "a", newline="") as f:
        csv.writer(f).writerow([now, data["temp"], data["vibration"], alert])

    print(now, data, "ALERT:", alert)

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_connect = on_connect
client.on_message = on_message

client.connect("broker.hivemq.com", 1883)

try:
    client.loop_forever()
except KeyboardInterrupt:
    print("Stopped")