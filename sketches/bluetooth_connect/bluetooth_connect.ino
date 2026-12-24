// Bluetooth connect: give your ESP32 its own name and connect to it from a phone.
// The LED blinks while waiting and stays on while a phone is connected.
// Anything you send from the phone is sent back, to prove the link works.

#include <BluetoothSerial.h>

const char DEVICE_NAME[] = "My-ESP32";   // change this to your own name

const int LED_PIN = 2;   // LED on the board

BluetoothSerial SerialBT;
bool wasConnected = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  SerialBT.begin(DEVICE_NAME);   // the phone will see this name

  Serial.print("Bluetooth is on. Look for: ");
  Serial.println(DEVICE_NAME);
}

void loop() {
  bool isConnected = SerialBT.hasClient();

  // Do this once, each time a phone connects or disconnects.
  if (isConnected != wasConnected) {
    wasConnected = isConnected;
    if (isConnected) {
      Serial.println("Phone connected");
      SerialBT.print("Hello from ");
      SerialBT.println(DEVICE_NAME);
    } else {
      Serial.println("Phone disconnected");
    }
  }

  if (isConnected) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, (millis() / 500) % 2);   // blink every half second
  }

  // Read one line from the phone, show it, and send it back.
  if (SerialBT.available()) {
    String message = SerialBT.readStringUntil('\n');
    message.trim();
    Serial.print("Phone says: ");
    Serial.println(message);
    SerialBT.print("ESP32 received: ");
    SerialBT.println(message);
  }

  delay(10);
}
