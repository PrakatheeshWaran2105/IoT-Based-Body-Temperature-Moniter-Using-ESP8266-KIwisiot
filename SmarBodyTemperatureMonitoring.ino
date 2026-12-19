
#include <ESP8266WiFi.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <KiwisIoT.h>

// =====================================
// WiFi Configuration
// =====================================
const char* ssid = "wifiname";
const char* pass = "wifipassword";

// KiwisIoT Dashboard ID
const char* topic = "dash_ID";

// KiwisIoT Initialization
KiwisIoT kiwisiot(ssid, pass, topic);

// =====================================
// DS18B20 Configuration
// =====================================
#define ONE_WIRE_BUS D4

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// =====================================
// Temperature Settings
// =====================================
const float TEMP_THRESHOLD = 38.0;

// Timing
unsigned long previousMillis = 0;
const unsigned long interval = 5000;

// =====================================
// Setup
// =====================================
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==================================");
  Serial.println(" SMART BODY TEMPERATURE MONITOR");
  Serial.println("==================================");

  // Initialize temperature sensor
  sensors.begin();

  Serial.print("DS18B20 Devices Found: ");
  Serial.println(sensors.getDeviceCount());

  if (sensors.getDeviceCount() == 0) {
    Serial.println("WARNING: Temperature Sensor Not Found");
  }

  // Initialize KiwisIoT and WiFi
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized");
}

// =====================================
// Main Loop
// =====================================
void loop() {

  // Maintain WiFi and MQTT connection
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    Serial.println();
    Serial.println("------ TEMPERATURE MONITORING ------");

    // Check sensor availability
    if (sensors.getDeviceCount() == 0) {

      Serial.println("ERROR: DS18B20 Not Detected");

      // Channel 2 - Sensor Status
      kiwisiot.send("2", "0");

      return;
    }

    // Read temperature
    sensors.requestTemperatures();

    float temperature = sensors.getTempCByIndex(0);

    // Validate sensor reading
    if (temperature == DEVICE_DISCONNECTED_C ||
        temperature < -55.0 ||
        temperature > 125.0) {

      Serial.println("ERROR: Invalid Temperature Reading");

      // Channel 2 - Sensor Disconnected
      kiwisiot.send("2", "0");

      return;
    }

    // Determine temperature status
    int temperatureStatus =
      (temperature >= TEMP_THRESHOLD) ? 1 : 0;

    // =================================
    // Serial Monitor Output
    // =================================

    Serial.print("Temperature: ");
    Serial.print(temperature, 2);
    Serial.println(" C");

    Serial.print("Temperature Status: ");

    if (temperatureStatus == 1) {
      Serial.println("HIGH");
    } else {
      Serial.println("NORMAL");
    }

    Serial.println("Sensor Status: CONNECTED");

    // =================================
    // Send Data to KiwisIoT
    // =================================

    // Channel 0 - Temperature
    kiwisiot.send("0", temperature);

    // Channel 1 - Temperature Status
    kiwisiot.send("1", temperatureStatus);

    // Channel 2 - Sensor Status
    kiwisiot.send("2", "1");

    Serial.println("Temperature Data Sent to KiwisIoT");

    Serial.println("-----------------------------------");
  }

  delay(10);
}
