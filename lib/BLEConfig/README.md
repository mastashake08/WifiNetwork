# BLEConfigManager

Manages BLE service for receiving WiFi credentials from mobile app.

## Features
- BLE server with WiFi configuration service
- SSID and Password characteristics
- Connection status monitoring
- Automatic callback when both credentials received
- BLE advertising management

## Usage

```cpp
#include "BLEConfigManager.h"

BLEConfigManager ble;

void onCredentials(const String& ssid, const String& password) {
    Serial.println("Received credentials!");
    // Save and use credentials...
}

void setup() {
    ble.init("WiFiNetwork");
    ble.setCredentialsCallback(onCredentials);
    ble.start();
}

void loop() {
    if (ble.isConnected()) {
        Serial.println("BLE client connected");
    }
    delay(1000);
}
```

## Methods
- `bool init(deviceName)` - Initialize BLE with device name
- `void start()` - Start BLE advertising
- `void stop()` - Stop BLE and clean up
- `bool isConnected()` - Check if client connected
- `void setCredentialsCallback(callback)` - Set callback function

## BLE Configuration

### Service UUID
`4fafc201-1fb5-459e-8fcc-c5c9c331914b`

### Characteristics
1. **SSID Characteristic**
   - UUID: `beb5483e-36e1-4688-b7f5-ea07361b26a8`
   - Property: Write
   - Max: 32 characters

2. **Password Characteristic**
   - UUID: `beb5483f-36e1-4688-b7f5-ea07361b26a8`
   - Property: Write
   - Max: 64 characters

## Mobile App Integration
Use apps like "nRF Connect" or "LightBlue" to:
1. Scan for "WiFiNetwork" device
2. Connect to device
3. Find WiFi Config service
4. Write SSID to SSID characteristic
5. Write Password to Password characteristic
6. Both values trigger the callback