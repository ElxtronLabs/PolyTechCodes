// Digital sensor modules: read an IR, LDR, PIR or similar module that sends a
// simple HIGH/LOW signal on its DO pin, and light the LED when it is triggered.
// Open Tools > Serial Monitor at 115200 baud to watch what the sensor does.

const int SENSOR_PIN = 13;   // the module's DO (digital out) pin
const int LED_PIN    = 2;    // the LED on the board

// Set what "triggered" looks like for your module:
//   IR obstacle module: LOW  when it sees something
//   PIR motion module:  HIGH when it sees movement
//   LDR light module:   often LOW in bright light (check yours)
const int TRIGGERED = LOW;

bool wasTriggered = false;

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Watching the sensor...");
}

void loop() {
  bool triggered = (digitalRead(SENSOR_PIN) == TRIGGERED);
  digitalWrite(LED_PIN, triggered ? HIGH : LOW);

  // Print only when it changes, so the Serial Monitor stays readable.
  if (triggered != wasTriggered) {
    wasTriggered = triggered;
    Serial.println(triggered ? "Detected!" : "clear");
  }

  delay(50);
}
