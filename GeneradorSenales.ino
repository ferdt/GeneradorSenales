#include <WiFi.h>
#include "WebUI.h"

// WiFi AP Credentials
const char* ssid = "SignalGen-ESP32";
const char* password = "password123";

WiFiServer server(80);

// State
int currentPin = 2;
int currentFreq = 1000; // Hz
int currentDuty = 50;   // %
bool isRunning = false;

// Configuration
const int resolution = 8; // 8-bit (0-255)

void applyPWM() {
  if (isRunning) {
    // Modern ESP32 v3.0 API: much cleaner!
    ledcAttach(currentPin, currentFreq, resolution);
    uint32_t dutyValue = (currentDuty * 255) / 100;
    ledcWrite(currentPin, dutyValue);
    Serial.printf("PWM Started -> Pin: %d, Freq: %dHz, Duty: %d%% (%d/255)\n", currentPin, currentFreq, currentDuty, dutyValue);
  } else {
    // Stop PWM safely
    ledcDetach(currentPin);
    pinMode(currentPin, OUTPUT);
    digitalWrite(currentPin, LOW);
    Serial.println("PWM Stopped");
  }
}

// Ultra-light JSON parser for integer fields to avoid ArduinoJson dependency
int extractInt(const String &json, const String &key) {
  int keyIdx = json.indexOf("\"" + key + "\"");
  if (keyIdx == -1) return -1;
  int colonIdx = json.indexOf(":", keyIdx);
  if (colonIdx == -1) return -1;
  
  // Skip spaces after colon
  int numStart = colonIdx + 1;
  while (numStart < json.length() && isSpace(json[numStart])) {
    numStart++;
  }
  
  int numEnd = numStart;
  while (numEnd < json.length() && (isDigit(json[numEnd]) || json[numEnd] == '-')) {
    numEnd++;
  }
  
  if (numEnd > numStart) {
    return json.substring(numStart, numEnd).toInt();
  }
  return -1;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Starting Resilient SignalGen ESP32 ---");

  // Setup WiFi Access Point
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  server.begin();
  Serial.println("Raw HTTP Server started on port 80");

  // Initialize state
  applyPWM();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  // Read first line of request (e.g., "GET /api/status HTTP/1.1")
  String requestLine = client.readStringUntil('\r');
  client.readStringUntil('\n'); // Consume the remainder of newline
  
  Serial.println("Request: " + requestLine);

  // Skip past headers
  while (client.available()) {
    String header = client.readStringUntil('\r');
    client.readStringUntil('\n');
    if (header == "" || header == "\r" || header == "\n") {
      break; // End of headers reached
    }
  }

  // -------------------------------
  // ROUTING LOGIC
  // -------------------------------
  
  // 1. Serve UI
  if (requestLine.indexOf("GET / ") != -1) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html; charset=utf-8");
    client.println("Connection: close");
    client.println();
    client.print(INDEX_HTML);
  }
  
  // 2. GET API Status
  else if (requestLine.indexOf("GET /api/status") != -1) {
    String json = "{\"freq\":" + String(currentFreq) + 
                  ",\"duty\":" + String(currentDuty) + 
                  ",\"pin\":" + String(currentPin) + 
                  ",\"running\":" + (isRunning ? "true" : "false") + "}";
                  
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: application/json");
    client.println("Access-Control-Allow-Origin: *");
    client.println("Content-Length: " + String(json.length()));
    client.println("Connection: close");
    client.println();
    client.print(json);
  }
  
  // 3. POST Config (Needs to read payload body)
  else if (requestLine.indexOf("POST /api/config") != -1) {
    // Short pause to ensure network buffers have filled the payload
    delay(20); 
    String body = "";
    while(client.available()) {
      body += (char)client.read();
    }
    
    Serial.println("Body: " + body);
    
    int f = extractInt(body, "freq");
    int d = extractInt(body, "duty");
    int p = extractInt(body, "pin");

    if (f >= 1) currentFreq = f;
    if (d >= 0 && d <= 100) currentDuty = d;
    if (p >= 0 && p != currentPin) {
      if (isRunning) ledcDetach(currentPin); // Turn off old
      currentPin = p;
    }

    if (isRunning) applyPWM(); // Update in real-time

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: application/json");
    client.println("Access-Control-Allow-Origin: *");
    client.println();
    client.print("{\"status\":\"ok\"}");
  }
  
  // 4. POST Start
  else if (requestLine.indexOf("POST /api/start") != -1) {
    isRunning = true;
    applyPWM();
    client.println("HTTP/1.1 200 OK");
    client.println("Access-Control-Allow-Origin: *");
    client.println();
    client.print("{\"status\":\"ok\"}");
  }
  
  // 5. POST Stop
  else if (requestLine.indexOf("POST /api/stop") != -1) {
    isRunning = false;
    applyPWM();
    client.println("HTTP/1.1 200 OK");
    client.println("Access-Control-Allow-Origin: *");
    client.println();
    client.print("{\"status\":\"ok\"}");
  }
  
  // 404 Not Found
  else {
    client.println("HTTP/1.1 404 Not Found");
    client.println("Connection: close");
    client.println();
  }

  // Give browser time to receive and close
  delay(1);
  client.stop();
}
