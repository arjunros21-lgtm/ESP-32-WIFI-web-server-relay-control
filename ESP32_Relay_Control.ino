#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Relay configuration
const int RELAY_PIN = 23;
const bool ACTIVE_HIGH = true;

// Web server
WebServer server(80);

bool relayOn = false;

// Control relay
void setRelay(bool on) {
  relayOn = on;

  if (ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  } else {
    digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  }

  Serial.println(on ? "Relay ON" : "Relay OFF");
}

// Main webpage
void handleRoot() {
  String state = relayOn ? "ON" : "OFF";
  String action = relayOn ? "/off" : "/on";
  String label = relayOn ? "TURN OFF" : "TURN ON";
  String color = relayOn ? "#b3261e" : "#1b6e3c";

  String html = "";

  html += "<!DOCTYPE html>";
  html += "<html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ESP32 Relay Control</title>";

  html += "<style>";
  html += "body{font-family:Arial,sans-serif;text-align:center;";
  html += "margin:60px 15px;background:#eef2f7;color:#1c2430;}";
  html += ".container{background:white;padding:30px;";
  html += "border-radius:15px;max-width:400px;margin:auto;";
  html += "box-shadow:0 4px 15px rgba(0,0,0,0.1);}";
  html += "button{font-size:20px;width:100%;max-width:320px;";
  html += "padding:18px;border:0;border-radius:10px;";
  html += "color:white;background:";
  html += color;
  html += ";cursor:pointer;font-weight:bold;}";
  html += "</style></head><body>";

  html += "<div class='container'>";
  html += "<h1>ESP32 Relay Control</h1>";
  html += "<h2>Relay Status: ";
  html += state;
  html += "</h2>";

  html += "<form method='POST' action='";
  html += action;
  html += "'>";
  html += "<button type='submit'>";
  html += label;
  html += "</button>";
  html += "</form></div></body></html>";

  server.send(200, "text/html", html);
}

// Redirect to homepage
void redirectHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

// Turn relay ON
void handleOn() {
  setRelay(true);
  redirectHome();
}

// Turn relay OFF
void handleOff() {
  setRelay(false);
  redirectHome();
}

// Connect to WiFi
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\\nWiFi Connected!");
    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\\nWiFi connection failed!");
    Serial.println("Check WiFi name and password.");
  }
}

// Setup
void setup() {
  Serial.begin(115200);

  // Initialize relay in OFF state
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);

  connectWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    server.on("/", HTTP_GET, handleRoot);
    server.on("/on", HTTP_POST, handleOn);
    server.on("/off", HTTP_POST, handleOff);

    server.onNotFound([]() {
      server.send(404, "text/plain", "404 - Page Not Found");
    });

    server.begin();

    Serial.println("Web Server Started!");
    Serial.print("Open browser: http://");
    Serial.println(WiFi.localIP());
  }
}

// Main loop
void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
}
