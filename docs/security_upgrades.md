# Security Upgrade Notes (Beyond the Basics)

The base project hardcodes `MASTER_PASSWORD`. For a more industry-realistic design:

## 1. Store password in EEPROM
```cpp
#include <EEPROM.h>
void savePassword(String p) {
  for (int i = 0; i < p.length(); i++) EEPROM.write(i, p[i]);
  EEPROM.write(p.length(), '\0');
}
String loadPassword() {
  String p = ""; char c;
  for (int i = 0; i < 8; i++) {
    c = EEPROM.read(i);
    if (c == '\0') break;
    p += c;
  }
  return p;
}
```
EEPROM survives power loss and allows changing the code at runtime.

## 2. Add a change-password mode
Use a hidden key (e.g. `A` held at boot) to enter a new code.

## 3. Tamper / door sensor
Add a magnetic reed switch on the door; if opened while locked, trigger the alarm immediately.

## 4. Remote alerts (ESP32)
Replace UNO with ESP32 and send a push/email via Wi-Fi (MQTT/IFTTT) on every unlock or alarm event.

## 5. Audit log
Log each access attempt (timestamp + success/fail) to EEPROM or an SD card for accountability.
