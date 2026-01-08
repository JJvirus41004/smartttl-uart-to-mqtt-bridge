# SmartTTL – UART to MQTT Bridge (ESP32)

## Overview
SmartTTL is an ESP32-based UART-to-MQTT bridge that reads serial data from a target device and streams it securely over MQTT (TLS). It enables remote monitoring, logging, and debugging of embedded systems without requiring a direct USB or TTL connection.

This is especially useful for long-duration testing and remotely deployed systems where physical access is limited.

## Hardware
- ESP32
- Target device with UART interface (TX/RX)

## Software
- Arduino IDE
- ESP32 Arduino Core
- MQTT Broker (TLS enabled)

## How It Works
- ESP32 listens to UART2 (RX/TX pins)
- Serial data is read line-by-line
- Data is timestamped and published to MQTT topics
- Logs can be viewed remotely using any MQTT client

## Key Features
- UART to MQTT serial streaming
- Secure MQTT communication (TLS)
- Long-duration serial logging
- Remote debugging without physical access
- Useful for validating system behavior after firmware updates

## Use Cases
- Long-duration testing without laptop connection
- Remote serial monitoring
- Field-deployed device debugging
- Wireless log collection
- Minor bug-fix validation using OTA updates

## Testing & Validation
SmartTTL was extensively tested during pre-deployment evaluation of an embedded device intended for industrial use. The system was
used to continuously stream UART logs over multiple long-duration test cycles, including uninterrupted runs exceeding 72 hours.

Additional intermittent testing was performed across multiple days to observe stability during power cycles, network interruptions,
and prolonged idle conditions. During these tests, no loss of UART log lines was observed under normal operating conditions. The solution
proved reliable for sustained serial monitoring without requiring a physically connected host system.

## Security Note
⚠️ WiFi and MQTT credentials are intentionally omitted from this repository for security reasons.

## File Description
- `SmartTTL.ino` – ESP32 firmware implementing UART-to-MQTT bridge
