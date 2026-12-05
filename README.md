# Network Connected Device

This project uses ESP32 and DHT22 sensor to read temperature and humidity and send it using MQTT.

## What it does
- ESP32 reads temperature and humidity from DHT22 every 5 seconds
- It sends data to MQTT broker (broker.hivemq.com)
- Topic used: avinash/task3/data
- If wifi or mqtt disconnects, data is saved in ESP32
- When connection comes back, saved data is sent again

## Hardware Used
- ESP32
- DHT22 sensor

## Wiring
- DHT22 VCC -> ESP32 3V3
- DHT22 GND -> ESP32 GND
- DHT22 DATA -> ESP32 D15

## How to run
1. Open Wokwi link: https://wokwi.com/projects/482548802317104129
2. Press Run button
3. Open Serial Monitor to see data

## Result
Tested in Wokwi. When offline, data was saved. After reconnect, saved data was sent. Screenshot is in repo.
