// OLED display (SSD1306, 128x64, I2C): show text and a live counter.
// Install two libraries first (Tools > Manage Libraries):
//   "Adafruit SSD1306"  and  "Adafruit GFX Library".
// On the ESP32 the I2C pins are SDA = GPIO 21 and SCL = GPIO 22.

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int WIDTH   = 128;
const int HEIGHT  = 64;
const int ADDRESS = 0x3C;    // most small OLEDs use 0x3C; try 0x3D if nothing shows

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);        // SDA, SCL on the ESP32

  if (!display.begin(SSD1306_SWITCHCAPVCC, ADDRESS)) {
    Serial.println("OLED not found. Check the wiring and the address.");
    while (true) { delay(10); }   // stop here
  }

  // Show a title for two seconds.
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println("ESP32");
  display.println("Robotics");
  display.display();
  delay(2000);
}

void loop() {
  int seconds = millis() / 1000;

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Seconds since start:");

  display.setTextSize(3);
  display.setCursor(0, 26);
  display.print(seconds);

  display.display();
  delay(200);
}
