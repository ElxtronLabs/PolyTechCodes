// WiFi LED control: the ESP32 makes its own WiFi network and serves a web page
// with On and Off buttons that switch the LED on the board.
// No router or internet is needed. Works on the ESP32, S2, S3, C3 and others.

#include <WiFi.h>
#include <WebServer.h>

const char DEVICE_NAME[] = "ESP32-LED";   // the WiFi name students connect to
const char PASSWORD[]    = "robotics";    // the WiFi password, at least 8 letters

const int LED_PIN = 2;   // the LED on the board

WebServer server(80);    // the web server listens on the normal web port
bool ledOn = false;

// Build the web page. The two buttons link to /on and /off on this same board.
String page() {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 LED</title><style>";
  html += "body{font-family:sans-serif;text-align:center;background:#0b1d20;color:#fff;padding-top:60px}";
  html += "a{display:inline-block;margin:12px;padding:18px 40px;border-radius:10px;";
  html += "font-size:22px;text-decoration:none;color:#fff}";
  html += ".on{background:#1a8f2a}.off{background:#c0392b}p{font-size:20px;margin-top:34px}";
  html += "</style></head><body><h1>ESP32 LED control</h1>";
  html += "<a class='on' href='/on'>Turn ON</a>";
  html += "<a class='off' href='/off'>Turn OFF</a>";
  html += "<p>The LED is now <b>";
  html += (ledOn ? "ON" : "OFF");
  html += "</b></p></body></html>";
  return html;
}

// What to do when the phone asks for each address.
void handleRoot() {
  server.send(200, "text/html", page());
}
void handleOn() {
  ledOn = true;
  digitalWrite(LED_PIN, HIGH);
  server.send(200, "text/html", page());
}
void handleOff() {
  ledOn = false;
  digitalWrite(LED_PIN, LOW);
  server.send(200, "text/html", page());
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(115200);

  WiFi.softAP(DEVICE_NAME, PASSWORD);        // start the board's own WiFi network

  Serial.print("Connect your phone to WiFi: ");
  Serial.println(DEVICE_NAME);
  Serial.print("Then open this address: http://");
  Serial.println(WiFi.softAPIP());           // usually 192.168.4.1

  // Send each address to the right function above.
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.begin();
}

void loop() {
  server.handleClient();                     // answer any phone that asks
}
