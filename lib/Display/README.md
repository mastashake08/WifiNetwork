# DisplayManager

Manages OLED display output using the heltec_unofficial library.

## Features
- Boot screen display
- BLE configuration mode display
- Access Point mode display with client count
- Error message display
- Auto-updating status information

## Usage

```cpp
#include "DisplayManager.h"
#include <heltec_unofficial.h>

DisplayManager display;

void setup() {
    // Power on display BEFORE heltec_setup()
    pinMode(36, OUTPUT);
    digitalWrite(36, LOW);
    delay(100);
    
    heltec_setup();
    display.init();
    
    // Show boot screen
    display.showBootScreen();
    delay(2000);
    
    // Show BLE mode
    display.showBLEMode(false);  // not connected
    
    // Show AP mode
    display.showAPMode("MyNetwork", "192.168.4.1", 2);
}

void loop() {
    heltec_loop();  // CRITICAL!
    // Update display...
}
```

## Methods
- `void init()` - Configure display settings
- `void showBootScreen()` - Show startup screen
- `void showBLEMode(connected)` - Show BLE configuration mode
- `void showAPMode(ssid, ip, clients)` - Show AP mode with status
- `void showSavingCredentials()` - Show "Saving..." message
- `void showError(message)` - Show error message

## Display API
Uses SSD1306Wire (ESP8266_SSD1306 library) - NOT U8g2!
- `display.clear()` - Clear display
- `display.drawString(x, y, text)` - Draw text
- `display.display()` - Update physical display
- Fonts: `ArialMT_Plain_10`, `ArialMT_Plain_16`, `ArialMT_Plain_24`