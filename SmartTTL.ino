#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>


// UART2 Pins
#define RXD2 16
#define TXD2 17


// WiFi Credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";          


// MQTT (Secure)
const char* mqtt_server = "your.mqtt.server";
const int mqtt_port = 8883;
const char* mqtt_user = "YOUR_MQTT_USERNAME";
const char* mqtt_password = "YOUR_MQTT_PASSWORD";
const char* mqtt_status_topic = "Serial_data/status";
const char* mqtt_bulk_topic = "Serial_data/serialBulk";
const char* mqtt_bulk_topicJSON = "Serial_data/serialBulk(JSON)";


// Secure client and MQTT
WiFiClientSecure secureClient;
PubSubClient client(secureClient);


String uart2Line = "";


void mqttLog(String msg) {
  String timeStamped = "[" + String(millis()) + "ms] " + msg;
  Serial.println(timeStamped);
  client.publish(mqtt_status_topic, timeStamped.c_str());
}


void connectWiFiAndMQTT() {
  WiFi.begin(ssid, password);
  Serial.print("🔌 (TTL) Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println();
  mqttLog("✅ (TTL)WiFi connected. IP: " + WiFi.localIP().toString());


  secureClient.setInsecure();  // ⚠️ Only use this if otplai.com allows it


  client.setServer(mqtt_server, mqtt_port);
  client.setBufferSize(2048);


  while (!client.connected()) {
    mqttLog("🔗 (TTL)Connecting to MQTT (TLS)...");
    if (client.connect("ESP32_UART2_TLS", mqtt_user, mqtt_password)) {
      mqttLog("✅ (TTL)MQTT connected over TLS.");
    } else {
      mqttLog("❌ (TTL)MQTT TLS connection failed. rc=" + String(client.state()));
      delay(3000);
    }
  }
}


void publishLineToMQTT(String line) {


  String cleanLine = stripANSICodes(line);
  String timeStamped = "[" + String(millis()) + "ms] " + cleanLine;


  bool ok1 = client.publish(mqtt_bulk_topic, timeStamped.c_str());
  Serial.println(timeStamped);


  String jsonPayload = "{";
  String safeLine = cleanLine;
  safeLine.replace("\"", "\\\"");  // escape quotes for JSON safety
  jsonPayload += "\"d1\": \"" + safeLine + "\",";


  jsonPayload += "\"header\": { \"h1\": \"SerialBulkJSON\" }";
  jsonPayload += "}";


  bool ok2 = client.publish(mqtt_bulk_topicJSON, jsonPayload.c_str());


  if (!ok1 || !ok2) {
    mqttLog("❌ (TTL)Failed to publish line to MQTT.");
  }
}


void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  delay(1000);


  mqttLog("🔄 (TTL)Booting ESP32 UART2 MQTT (Secure)...");
  connectWiFiAndMQTT();
  mqttLog("📡 (TTLReady to stream UART2 to MQTT over TLS...");
}


String stripANSICodes(const String& input) {
  String output = "";
  bool inEscape = false;


  for (int i = 0; i < input.length(); i++) {
    char c = input[i];


    if (c == 0x1B) { // ESC
      inEscape = true;
    } else if (inEscape && c == 'm') {
      inEscape = false;
      continue; // skip this 'm'
    } else if (!inEscape) {
      output += c;
    }
  }
  return output;
}


void loop() {
  client.loop();  // 🔁 Always call this first to keep MQTT connection alive


  // Process 1 char at a time (non-blocking)
  if (Serial2.available()) {
    char c = Serial2.read();


    if (c == '\n' || c == '\r') {
      if (uart2Line.length() > 0) {
        publishLineToMQTT(uart2Line);
        uart2Line = "";
        delay(5);  // ⚠️ Small delay to prevent MQTT flooding
      }
    } else {
      uart2Line += c;
    }
  }


  // Auto-reconnect if disconnected
  if (!client.connected()) {
    connectWiFiAndMQTT();
  }
}
