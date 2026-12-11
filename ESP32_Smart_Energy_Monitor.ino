
/*
  RAJAN ROBOTICS
  Project 15: ESP32 Wi-Fi Smart Energy Monitoring System

  Hardware:
  ESP32 DevKit V1
  PZEM-004T V3.0 (100A CT version)

  Library:
  PZEM-004T-v30 by mandulaj

  UART:
  ESP32 RX2 = GPIO16
  ESP32 TX2 = GPIO17

  IMPORTANT:
  Protect ESP32 UART RX from 5V signals using
  a suitable level-shifting interface.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <PZEM004Tv30.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// UART2 pins
#define PZEM_RX_PIN 16
#define PZEM_TX_PIN 17

// PZEM object
PZEM004Tv30 pzem(Serial2, PZEM_RX_PIN, PZEM_TX_PIN);

// Web server
WebServer server(80);

// Measurement variables
float voltage = NAN;
float current = NAN;
float power = NAN;
float energy = NAN;
float frequency = NAN;
float pf = NAN;

unsigned long previousRead = 0;
const unsigned long READ_INTERVAL = 2000;

// Read measurements
void readEnergyData() {
  voltage = pzem.voltage();
  current = pzem.current();
  power = pzem.power();
  energy = pzem.energy();
  frequency = pzem.frequency();
  pf = pzem.pf();
}

// Convert float to JSON string
String jsonValue(float value, int decimals) {
  if (isnan(value)) {
    return "null";
  }
  return String(value, decimals);
}

// API endpoint
void handleData() {
  String json = "{";

  json += "\"voltage\":" + jsonValue(voltage, 1) + ",";
  json += "\"current\":" + jsonValue(current, 3) + ",";
  json += "\"power\":" + jsonValue(power, 1) + ",";
  json += "\"energy\":" + jsonValue(energy, 3) + ",";
  json += "\"frequency\":" + jsonValue(frequency, 1) + ",";
  json += "\"pf\":" + jsonValue(pf, 2);

  json += "}";

  server.send(200, "application/json", json);
}

// Dashboard
void handleRoot() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Energy Monitor</title>

<style>
body {
  font-family: Arial;
  background: #101827;
  color: white;
  text-align: center;
  margin: 0;
  padding: 15px;
}

h1 {
  color: #ff5555;
}

.subtitle {
  color: #b9c4d3;
}

.container {
  display: grid;
  grid-template-columns: repeat(auto-fit,minmax(140px,1fr));
  gap: 12px;
  max-width: 650px;
  margin: auto;
}

.card {
  background: #243247;
  padding: 20px 10px;
  border-radius: 12px;
}

.value {
  font-size: 25px;
  font-weight: bold;
  color: #42d9a0;
}

.label {
  color: #cbd5e1;
  margin-bottom: 12px;
}

.footer {
  margin-top: 25px;
  color: #b9c4d3;
  font-size: 13px;
}
</style>
</head>

<body>

<h1>RAJAN ROBOTICS</h1>
<p class="subtitle">
ESP32 Wi-Fi Smart Energy Monitoring System
</p>

<div class="container">

<div class="card">
<div class="label">Voltage</div>
<div class="value" id="voltage">--</div>
V
</div>

<div class="card">
<div class="label">Current</div>
<div class="value" id="current">--</div>
A
</div>

<div class="card">
<div class="label">Active Power</div>
<div class="value" id="power">--</div>
W
</div>

<div class="card">
<div class="label">Energy</div>
<div class="value" id="energy">--</div>
kWh
</div>

<div class="card">
<div class="label">Frequency</div>
<div class="value" id="frequency">--</div>
Hz
</div>

<div class="card">
<div class="label">Power Factor</div>
<div class="value" id="pf">--</div>
</div>

</div>

<p class="footer">
Rajan Robotics | Vision to Reality
<br>
Live measurements update every 2 seconds.
</p>

<script>
function displayValue(id, value, digits) {
  document.getElementById(id).textContent =
    value === null ? "No data" : Number(value).toFixed(digits);
}

async function updateData() {
  try {
    const response = await fetch('/api');
    const data = await response.json();

    displayValue('voltage', data.voltage, 1);
    displayValue('current', data.current, 3);
    displayValue('power', data.power, 1);
    displayValue('energy', data.energy, 3);
    displayValue('frequency', data.frequency, 1);
    displayValue('pf', data.pf, 2);

  } catch (error) {
    console.log("Dashboard update failed", error);
  }
}

updateData();
setInterval(updateData, 2000);
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void setup() {

  Serial.begin(115200);

  // Start PZEM UART
  Serial2.begin(
    9600,
    SERIAL_8N1,
    PZEM_RX_PIN,
    PZEM_TX_PIN
  );

  delay(1000);

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("Smart Energy Monitoring System");

  Serial.print("Wi-Fi SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  // Web server routes
  server.on("/", handleRoot);
  server.on("/api", handleData);

  server.begin();

  Serial.println("Web server started");
}

void loop() {

  server.handleClient();

  if (millis() - previousRead >= READ_INTERVAL) {

    previousRead = millis();

    readEnergyData();

    Serial.println("--------------------------");

    if (isnan(voltage)) {
      Serial.println("PZEM communication error");
    } else {
      Serial.print("Voltage: ");
      Serial.print(voltage);
      Serial.println(" V");

      Serial.print("Current: ");
      Serial.print(current);
      Serial.println(" A");

      Serial.print("Power: ");
      Serial.print(power);
      Serial.println(" W");

      Serial.print("Energy: ");
      Serial.print(energy);
      Serial.println(" kWh");

      Serial.print("Frequency: ");
      Serial.print(frequency);
      Serial.println(" Hz");

      Serial.print("Power Factor: ");
      Serial.println(pf);
    }
  }
}
