// Bluetooth keyboard: the ESP32 acts as a wireless keyboard (a HID device)
// and types "Hello World" every 10 seconds.
// Open an empty note on the phone or laptop first, because the text goes
// into whatever app is open.
// Needs the esp32 boards package by Espressif, version 3.3 or newer.

const char DEVICE_NAME[] = "My-ESP32-Keyboard";   // change this to your own name
const char MESSAGE[] = "Hello World\n";           // \n presses Enter
const unsigned long INTERVAL = 10000;             // 10000 ms = 10 seconds

const int LED_PIN = 2;   // on while a phone or laptop is connected

// The Bluetooth library changed in version 4, so there are two setups below.
#if ESP_ARDUINO_VERSION_MAJOR >= 4
  #include <BLE.h>
  BLECharacteristic keyReport;
#elif ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 3, 0)
  #include <BLEDevice.h>
  #include <BLEHIDDevice.h>
  #include <BLESecurity.h>
  BLECharacteristic *keyReport;
#else
  #error "Update esp32 by Espressif Systems in Tools > Board > Boards Manager"
#endif

volatile bool connected = false;
unsigned long lastTime = 0;

// Tells the phone what this device is: a keyboard that sends 8 bytes at a time.
const uint8_t REPORT_MAP[] = {
  0x05, 0x01, 0x09, 0x06, 0xA1, 0x01, 0x85, 0x01,   // keyboard, report number 1
  0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7, 0x15, 0x00,   // Shift, Ctrl and similar keys
  0x25, 0x01, 0x75, 0x01, 0x95, 0x08, 0x81, 0x02,
  0x95, 0x01, 0x75, 0x08, 0x81, 0x01,               // one unused byte
  0x95, 0x06, 0x75, 0x08, 0x15, 0x00, 0x25, 0x65,   // up to 6 keys at once
  0x19, 0x00, 0x29, 0x65, 0x81, 0x00, 0xC0
};

void sendReport(uint8_t shift, uint8_t key) {
  uint8_t report[8] = {shift, 0, key, 0, 0, 0, 0, 0};
#if ESP_ARDUINO_VERSION_MAJOR >= 4
  keyReport.setValue(report, sizeof(report));
  keyReport.notify();
#else
  keyReport->setValue(report, sizeof(report));
  keyReport->notify();
#endif
  delay(20);
}

// Press and release the key for one character.
void typeChar(char c) {
  const uint8_t SHIFT = 0x02;
  uint8_t shift = 0;
  uint8_t key = 0;

  if (c >= 'a' && c <= 'z') {
    key = 4 + (c - 'a');          // keyboards number the letters from 4
  } else if (c >= 'A' && c <= 'Z') {
    key = 4 + (c - 'A');
    shift = SHIFT;
  } else if (c >= '1' && c <= '9') {
    key = 30 + (c - '1');
  } else if (c == '0') {
    key = 39;
  } else if (c == '\n') {
    key = 40;                     // Enter
  } else if (c == ' ') {
    key = 44;
  } else {
    return;                       // skip characters not listed here
  }

  sendReport(shift, key);         // key down
  sendReport(0, 0);               // key up
}

void typeText(const char *text) {
  while (*text && connected) {
    typeChar(*text);
    text++;
  }
}

#if ESP_ARDUINO_VERSION_MAJOR >= 4

void startKeyboard() {            // setup for version 4
  BLE.begin(DEVICE_NAME);
  BLESecurity security = BLE.getSecurity();
  security.setAuthenticationMode(true, false, true);   // remember paired devices

  BLEServer server = BLE.createServer();
  server.onConnect([](BLEServer s, const BLEConnInfo &info) {
    lastTime = millis();
    connected = true;
  });
  server.onDisconnect([](BLEServer s, const BLEConnInfo &info, uint8_t reason) {
    connected = false;
    BLE.startAdvertising();       // let it connect again
  });

  BLEHIDDevice hid(server);
  hid.manufacturer("Espressif");
  hid.pnp(0x01, 0x02E5, 0x0001, 0x0100);
  hid.hidInfo(0x00, 0x01);
  hid.reportMap(REPORT_MAP, sizeof(REPORT_MAP));
  keyReport = hid.inputReport(1);
  server.start();

  BLEAdvertising advertising = BLE.getAdvertising();
  advertising.setAppearance(0x03C1);                   // show a keyboard icon
  advertising.setScanResponse(true);
  advertising.start();
}

#else

class ConnectionEvents : public BLEServerCallbacks {
  void onConnect(BLEServer *server) {
    // Lets a device that was paired earlier receive keys again.
    BLEDescriptor *notify = keyReport->getDescriptorByUUID(BLEUUID((uint16_t)0x2902));
    if (notify) ((BLE2902 *)notify)->setNotifications(true);
    lastTime = millis();
    connected = true;
  }
  void onDisconnect(BLEServer *server) {
    connected = false;
    BLEDevice::startAdvertising();   // let it connect again
  }
};

void startKeyboard() {            // setup for version 3.3
  BLEDevice::init(DEVICE_NAME);
  BLESecurity::setAuthenticationMode(true, false, true);   // remember paired devices

  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ConnectionEvents());

  BLEHIDDevice *hid = new BLEHIDDevice(server);
  hid->manufacturer()->setValue("Espressif");
  hid->pnp(0x01, 0x02E5, 0x0001, 0x0100);
  hid->hidInfo(0x00, 0x01);
  hid->reportMap((uint8_t *)REPORT_MAP, sizeof(REPORT_MAP));
  keyReport = hid->inputReport(1);
  hid->startServices();

  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->setAppearance(0x03C1);                      // show a keyboard icon
  advertising->addServiceUUID(hid->hidService()->getUUID());
  advertising->setScanResponse(true);
  advertising->start();
}

#endif

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  startKeyboard();
  Serial.print("Keyboard is on. Pair with: ");
  Serial.println(DEVICE_NAME);
}

void loop() {
  digitalWrite(LED_PIN, connected ? HIGH : LOW);

  if (connected && millis() - lastTime >= INTERVAL) {
    lastTime = millis();
    typeText(MESSAGE);
    Serial.println("Typed the message");
  }

  delay(10);
}
