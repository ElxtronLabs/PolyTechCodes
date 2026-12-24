// Blink: turn the LED on the ESP32 board on and off.
// No wiring needed. Use this first to check that uploading works.

const int LED_PIN = 2;   // most 30-pin ESP32 DevKit boards have an LED on GPIO 2

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(1000);                  // wait 1000 ms (1 second)
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(1000);
}
