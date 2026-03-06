# WiFiManager

Manages WiFi Access Point creation and monitoring.

## Features
- Create WiFi Access Point
- Configure SSID, password, channel, max clients
- Monitor connected clients
- Get AP status and IP information
- Input validation for SSID and password

## Usage

```cpp
#include "WiFiManager.h"

WiFiManager wifi;

void setup() {
    wifi.init();
    
    // Start Access Point
    bool success = wifi.startAccessPoint("MyNetwork", "MyPassword123");
    
    if (success) {
        Serial.print("AP IP: ");
        Serial.println(wifi.getAPIP());
    }
}

void loop() {
    // Check connected clients
    int clients = wifi.getConnectedClients();
    Serial.print("Connected clients: ");
    Serial.println(clients);
    
    delay(5000);
}
```

## Methods
- `void init()` - Initialize WiFi manager
- `bool startAccessPoint(ssid, password)` - Start AP
- `void stopAccessPoint()` - Stop AP
- `bool isAPActive()` - Check if AP is running
- `int getConnectedClients()` - Get client count
- `String getAPSSID()` - Get current SSID
- `String getAPIP()` - Get AP IP address

## Configuration
- Channel: 1
- Max Clients: 4
- Hidden: false (SSID broadcast enabled)

## Validation
- SSID: 1-32 characters
- Password: 8-64 characters (or empty for open network)