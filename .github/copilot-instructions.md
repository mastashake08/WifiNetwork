# GitHub Copilot Instructions - WiFiNetwork

## Project Overview
This is a WiFi Access Point configuration application for the **Heltec WiFi LoRA 32 V3** board that:
- Shows WiFi network status on the built-in OLED display
- Toggles between AP mode and BLE configuration mode via PRG button press
- Allows users to configure WiFi SSID and Password through BLE when in BLE mode
- Saves credentials to Preferences (NVS) for persistence across reboots
- Creates a WiFi Access Point with configured credentials when not in BLE mode
- Automatically starts in BLE mode if no credentials are stored

## Hardware Specifications

### Heltec WiFi LoRA 32 V3
- **MCU**: ESP32-S3FN8
- **Display**: 0.96" OLED (128x64) SSD1306
- **WiFi**: Built-in ESP32-S3 WiFi
- **BLE**: Built-in ESP32-S3 Bluetooth Low Energy

### Pin Definitions (Heltec V3)
```cpp
// OLED Display
#define OLED_SDA     17
#define OLED_SCL     18
#define OLED_RST     21

// Display Power Control
#define VEXT_CTRL    36  // OLED power control (LOW = ON)

// PRG Button
#define PRG_BUTTON   0   // Built-in PRG button (LOW when pressed)

// Built-in LED (optional for status indication)
#define LED_WHITE    35
```

## Architecture Principles

### Modular Design
All code MUST follow a modular architecture. Each functional component should be self-contained in separate header/source files with clear interfaces.

### Required Module Structure

#### 1. **WiFiManager Module** (`lib/WiFiManager/`)
- Create and manage WiFi Access Point
- Store and retrieve AP SSID and Password
- Monitor AP status and connected clients
- Interface: `WiFiManager.h` / `WiFiManager.cpp`
- Methods:
  - `void init()`
  - `bool hasCredentials()` - Check if SSID/Password stored in Preferences
  - `bool startAccessPoint(const String& ssid, const String& password)`
  - `void stopAccessPoint()`
  - `bool isAPActive()`
  - `int getConnectedClients()`
  - `String getAPSSID()`
  - `String getAPIP()`

#### 2. **BLEConfigManager Module** (`lib/BLEConfig/`)
- Handle BLE server for configuration
- Create characteristics for SSID and Password input
- Provide callbacks when credentials are received
- Interface: `BLEConfigManager.h` / `BLEConfigManager.cpp`
- Methods:
  - `void init(const String& deviceName = "WiFiNetwork")`
  - `void start()` - Start BLE advertising
  - `void stop()` - Stop BLE and clean up
  - `bool isConnected()`
  - `void setCredentialsCallback(void (*callback)(const String& ssid, const String& password))`

#### 3. **DisplayManager Module** (`lib/Display/`)
- Initialize and manage the OLED display using heltec library
- Display current mode (BLE Config or AP Active)
- Show AP credentials, IP address, client count
- Show BLE connection status
- Interface: `DisplayManager.h` / `DisplayManager.cpp`
- Methods:
  - `void init()` - Configure display after heltec_setup()
  - `void showBootScreen()`
  - `void showBLEMode(bool connected)`
  - `void showAPMode(const String& ssid, const String& ip, int clients)`
  - `void showSavingCredentials()`
  - `void showError(const String& message)`

#### 4. **PreferencesManager Module** (`lib/Preferences/`)
- Store and retrieve WiFi credentials persistently using ESP32 Preferences library
- Interface: `PreferencesManager.h` / `PreferencesManager.cpp`
- Methods:
  - `void init()`
  - `bool hasCredentials()`
  - `void saveCredentials(const String& ssid, const String& password)`
  - `String loadSSID()`
  - `String loadPassword()`
  - `void clearCredentials()`

#### 5. **ButtonManager Module** (`lib/Button/`)
- Handle PRG button with debouncing
- Detect single press to toggle modes
- Interface: `ButtonManager.h` / `ButtonManager.cpp`
- Methods:
  - `void init()`
  - `void update()` - Must be called frequently in loop()
  - `void setButtonPressCallback(void (*callback)())`

## Display API Guidelines

### CRITICAL: Heltec Display Usage
The heltec_unofficial library uses **ESP8266_SSD1306** library (SSD1306Wire class), NOT U8g2.

**Correct initialization pattern:**
```cpp
void setup() {
    Serial.begin(115200);
    
    // CRITICAL: Power on display BEFORE heltec_setup()
    pinMode(VEXT_CTRL, OUTPUT);
    digitalWrite(VEXT_CTRL, LOW);  // LOW = ON
    delay(100);
    
    // Initialize heltec hardware (includes display, I2C)
    heltec_setup();
    
    // Now configure display settings
    display.setTextAlignment(TEXT_ALIGN_LEFT);
    display.setFont(ArialMT_Plain_10);
}

void loop() {
    // CRITICAL: Must call heltec_loop() in every loop iteration
    heltec_loop();
    
    // Your code here...
}
```

### Display API Reference
```cpp
// Clear display buffer
display.clear();

// Set font (ArialMT_Plain_10, ArialMT_Plain_16, ArialMT_Plain_24)
display.setFont(ArialMT_Plain_10);

// Draw text at x, y position (y is TOP of text)
display.drawString(x, y, "Text");

// Get text width for centering
int width = display.getStringWidth("Text");

// Draw horizontal/vertical lines
display.drawHorizontalLine(x, y, width);
display.drawVerticalLine(x, y, height);

// Draw rectangles
display.drawRect(x, y, width, height);
display.fillRect(x, y, width, height);

// Set color (for invert effects - WHITE or BLACK)
display.setColor(WHITE);  // Draw in white
display.setColor(BLACK);  // Draw in black (useful for inverted text)

// Update physical display (must call after all drawing)
display.display();
```

**DO NOT USE U8g2 API** - Methods like `clearBuffer()`, `sendBuffer()`, `drawStr()`, `setFontRefHeightExtendedText()` are WRONG.

## Application State Machine

### Operating Modes
1. **BLE Configuration Mode**
   - BLE server active, advertising as "WiFiNetwork"
   - Accept SSID and Password via BLE characteristics
   - Display shows "BLE Config Mode" and connection status
   - Save credentials to Preferences when received
   - Exit to AP mode after credentials saved

2. **Access Point Mode**
   - WiFi AP active with configured SSID and Password
   - Display shows AP SSID, IP address, and connected client count
   - PRG button press switches to BLE mode

### Boot Behavior
```cpp
void setup() {
    // 1. Initialize hardware
    // 2. Check if credentials exist in Preferences
    // 3. If NO credentials -> Start BLE mode
    // 4. If credentials exist -> Start AP mode
}
```

### Mode Switching
```cpp
void onButtonPress() {
    if (currentMode == AP_MODE) {
        // Stop AP, start BLE
        currentMode = BLE_MODE;
    } else if (currentMode == BLE_MODE) {
        // Stop BLE, start AP (if credentials exist)
        currentMode = AP_MODE;
    }
}
```

## BLE Characteristics

### Service UUID
- `4fafc201-1fb5-459e-8fcc-c5c9c331914b`

### Characteristics
1. **WiFi SSID Characteristic**
   - UUID: `beb5483e-36e1-4688-b7f5-ea07361b26a8`
   - Properties: Write
   - Max length: 32 characters

2. **WiFi Password Characteristic**  
   - UUID: `beb5483f-36e1-4688-b7f5-ea07361b26a8`
   - Properties: Write
   - Max length: 64 characters

### BLE Callback Pattern
```cpp
void onCredentialsReceived(const String& ssid, const String& password) {
    // Display "Saving..." message
    displayManager.showSavingCredentials();
    
    // Save to Preferences
    preferencesManager.saveCredentials(ssid, password);
    
    // Stop BLE mode
    bleConfigManager.stop();
    
    // Start AP mode
    wifiManager.startAccessPoint(ssid, password);
    
    // Update display
    displayManager.showAPMode(ssid, wifiManager.getAPIP(), 0);
}
```

## WiFi Access Point Configuration

### Default AP Settings
```cpp
#define AP_CHANNEL      1       // WiFi channel
#define AP_MAX_CLIENTS  4       // Maximum simultaneous clients
#define AP_HIDDEN       false   // Broadcast SSID
```

### AP Startup Pattern
```cpp
bool WiFiManager::startAccessPoint(const String& ssid, const String& password) {
    Serial.println("Starting WiFi Access Point...");
    Serial.print("SSID: ");
    Serial.println(ssid);
    
    WiFi.mode(WIFI_AP);
    
    bool success = WiFi.softAP(
        ssid.c_str(),
        password.c_str(),
        AP_CHANNEL,
        AP_HIDDEN,
        AP_MAX_CLIENTS
    );
    
    if (success) {
        IPAddress ip = WiFi.softAPIP();
        Serial.print("AP IP address: ");
        Serial.println(ip);
        return true;
    }
    
    Serial.println("Failed to start AP!");
    return false;
}
```

## Coding Standards

### File Organization
```
src/
  main.cpp              # Main application loop, orchestration only
lib/
  WiFiManager/
    WiFiManager.h
    WiFiManager.cpp
    README.md
  BLEConfig/
    BLEConfigManager.h
    BLEConfigManager.cpp
    README.md
  Display/
    DisplayManager.h
    DisplayManager.cpp
    README.md
  Preferences/
    PreferencesManager.h
    PreferencesManager.cpp
    README.md
  Button/
    ButtonManager.h
    ButtonManager.cpp
    README.md
```

### Code Style
- Use **PascalCase** for class names: `WiFiManager`, `BLEConfigManager`
- Use **camelCase** for methods and variables: `hasCredentials()`, `isAPActive`
- Use **UPPER_SNAKE_CASE** for constants: `AP_CHANNEL`, `PRG_BUTTON`
- Include header guards in all `.h` files
- Add comprehensive comments for public interfaces
- Keep `main.cpp` minimal - only initialize modules and coordinate between them

### Main Application Pattern
```cpp
#include <Arduino.h>
#include <heltec_unofficial.h>
#include "WiFiManager.h"
#include "BLEConfigManager.h"
#include "DisplayManager.h"
#include "PreferencesManager.h"
#include "ButtonManager.h"

// Pin definitions
#define PRG_BUTTON 0
#define VEXT_CTRL 36

// Module instances
WiFiManager wifiManager;
BLEConfigManager bleConfigManager;
DisplayManager displayManager;
PreferencesManager preferencesManager;
ButtonManager buttonManager;

// Application state
enum Mode { BLE_MODE, AP_MODE };
Mode currentMode = BLE_MODE;

void onButtonPress() {
    // Toggle between modes
}

void onCredentialsReceived(const String& ssid, const String& password) {
    // Save and switch to AP mode
}

void setup() {
    Serial.begin(115200);
    
    // Power on display BEFORE heltec_setup()
    pinMode(VEXT_CTRL, OUTPUT);
    digitalWrite(VEXT_CTRL, LOW);
    delay(100);
    
    // Initialize Heltec hardware
    heltec_setup();
    
    // Initialize all modules
    displayManager.init();
    preferencesManager.init();
    buttonManager.init();
    wifiManager.init();
    bleConfigManager.init();
    
    // Set callbacks
    buttonManager.setButtonPressCallback(onButtonPress);
    bleConfigManager.setCredentialsCallback(onCredentialsReceived);
    
    // Check for stored credentials
    if (preferencesManager.hasCredentials()) {
        // Start in AP mode
        String ssid = preferencesManager.loadSSID();
        String password = preferencesManager.loadPassword();
        wifiManager.startAccessPoint(ssid, password);
        displayManager.showAPMode(ssid, wifiManager.getAPIP(), 0);
        currentMode = AP_MODE;
    } else {
        // Start in BLE mode
        bleConfigManager.start();
        displayManager.showBLEMode(false);
        currentMode = BLE_MODE;
    }
}

void loop() {
    // CRITICAL: Call heltec_loop() first
    heltec_loop();
    
    // Update button manager
    buttonManager.update();
    
    // Update display based on current mode
    if (currentMode == AP_MODE) {
        int clients = wifiManager.getConnectedClients();
        displayManager.showAPMode(
            wifiManager.getAPSSID(),
            wifiManager.getAPIP(),
            clients
        );
    } else if (currentMode == BLE_MODE) {
        displayManager.showBLEMode(bleConfigManager.isConnected());
    }
    
    delay(10);
}
```

## Error Handling
- Always check initialization return values
- Log errors to Serial for debugging
- Display critical errors on OLED with clear messages
- Provide fallback behavior (e.g., start BLE mode if AP fails)

## Display Layout Examples

### BLE Configuration Mode
```
+---------------------------+
| WiFiNetwork Config        |
+---------------------------+
| BLE: Waiting...           |
| (or)                      |
| BLE: Connected            |
|                           |
| Use app to configure:     |
| - SSID                    |
| - Password                |
|                           |
| Press PRG to exit         |
+---------------------------+
```

### Access Point Mode
```
+---------------------------+
| WiFi Access Point         |
+---------------------------+
| SSID: MyNetwork           |
| Pass: ********            |
| IP:   192.168.4.1         |
|                           |
| Clients: 2/4              |
|                           |
| Press PRG for BLE config  |
+---------------------------+
```

## Testing Approach
- Test BLE connection with nRF Connect app or similar
- Test WiFi AP with multiple devices
- Test mode switching with PRG button
- Test boot behavior with and without stored credentials
- Test Preferences persistence across power cycles
- Verify display updates in both modes

## Required Libraries
```ini
; In platformio.ini
lib_deps = 
    https://github.com/ropg/heltec_esp32_lora_v3
```

## Important Notes
- **Always** call `pinMode(VEXT_CTRL, OUTPUT); digitalWrite(VEXT_CTRL, LOW);` BEFORE `heltec_setup()`
- **Always** call `heltec_loop()` at the start of `loop()`
- Use `display.display()` to update the physical screen after drawing
- WiFi and BLE cannot run simultaneously - switch between modes
- Store credentials in NVS Preferences for persistence
- Clear credentials with `PreferencesManager::clearCredentials()` for factory reset

## Security Considerations
- Validate SSID length (1-32 characters)
- Validate Password length (8-64 characters for WPA2)
- Consider adding password visibility toggle on display
- Consider adding "Factory Reset" option (long press PRG button)
- Log security events (connection attempts, credential changes)
