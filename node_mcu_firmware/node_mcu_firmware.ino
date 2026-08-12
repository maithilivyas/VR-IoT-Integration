#include <WiFi.h>
#include <WebServer.h>

// ==========================================
// CONFIGURATION
// ==========================================
const char* ssid     = "VR";     // Replace with your Wi-Fi name
const char* password = ""; // Replace with your Wi-Fi password

const int LED_PIN = 2; // Built-in LED on ESP32 Dev Module is usually GPIO 2 (active-high)
bool ledState = false;

WebServer server(80);

// ==========================================
// WEB PAGES & RESPONSES
// ==========================================
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<title>VR IoT Controller</title>";
  html += "<style>";
  html += "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: radial-gradient(circle at top, #1e293b, #0f172a); color: #f8fafc; height: 100vh; margin: 0; display: flex; align-items: center; justify-content: center; overflow: hidden; }";
  html += ".card { background: rgba(255, 255, 255, 0.05); backdrop-filter: blur(16px); border: 1px solid rgba(255, 255, 255, 0.1); border-radius: 24px; padding: 40px; width: 320px; text-align: center; box-shadow: 0 8px 32px 0 rgba(0, 0, 0, 0.37); }";
  html += "h1 { font-size: 24px; margin-bottom: 8px; font-weight: 600; letter-spacing: 0.5px; }";
  html += "p { color: #94a3b8; font-size: 14px; margin-bottom: 30px; }";
  html += ".btn { background: linear-gradient(135deg, #3b82f6, #8b5cf6); border: none; color: white; padding: 15px 32px; text-align: center; text-decoration: none; display: inline-block; font-size: 16px; font-weight: 600; border-radius: 50px; cursor: pointer; transition: all 0.3s ease; box-shadow: 0 4px 15px rgba(59, 130, 246, 0.4); }";
  html += ".btn:hover { transform: translateY(-2px); box-shadow: 0 6px 20px rgba(59, 130, 246, 0.6); }";
  html += ".btn:active { transform: translateY(1px); }";
  html += ".status-indicator { width: 12px; height: 12px; border-radius: 50%; display: inline-block; margin-right: 8px; vertical-align: middle; transition: background 0.3s ease; }";
  html += ".status-text { font-size: 14px; color: #cbd5e1; }";
  html += ".status-container { margin-top: 25px; padding: 10px; background: rgba(255,255,255,0.02); border-radius: 12px; border: 1px solid rgba(255,255,255,0.05); }";
  html += "</style></head><body>";
  
  html += "<div class=\"card\">";
  html += "<h1>VR IoT Light</h1>";
  html += "<p>Physical LED Controller Node</p>";
  html += "<button class=\"btn\" onclick=\"toggleLED()\">Toggle LED</button>";
  html += "<div class=\"status-container\">";
  html += "<span id=\"indicator\" class=\"status-indicator\" style=\"background: " + String(ledState ? "#10b981" : "#ef4444") + ";\"></span>";
  html += "<span id=\"statusText\" class=\"status-text\">State: " + String(ledState ? "ON" : "OFF") + "</span>";
  html += "</div>";
  html += "</div>";
  
  html += "<script>";
  html += "function toggleLED() {";
  html += "  fetch('/led/toggle')";
  html += "    .then(response => response.json())";
  html += "    .then(data => {";
  html += "      document.getElementById('indicator').style.background = data.state ? '#10b981' : '#ef4444';";
  html += "      document.getElementById('statusText').innerText = 'State: ' + (data.state ? 'ON' : 'OFF');";
  html += "    });";
  html += "}";
  html += "</script>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

void handleLedOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH); // Turn LED on (ESP32 is active-high)
  server.send(200, "application/json", "{\"state\":true}");
}

void handleLedOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW); // Turn LED off (ESP32 is active-high)
  server.send(200, "application/json", "{\"state\":false}");
}

void handleLedToggle() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW); // Active-high logic
  server.send(200, "application/json", "{\"state\":" + String(ledState ? "true" : "false") + "}");
}

// ==========================================
// SETUP & LOOP
// ==========================================
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Initialize with LED off (active-high)

  // Connect to Wi-Fi
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Wi-Fi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Define HTTP routes
  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.on("/led/toggle", handleLedToggle);

  server.begin();
  Serial.println("HTTP Web Server started");
}

void loop() {
  server.handleClient();
}
