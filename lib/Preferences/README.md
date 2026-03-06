# PreferencesManager

Manages persistent storage of WiFi credentials using ESP32 NVS (Non-Volatile Storage).

## Features
- Store WiFi SSID and Password persistently
- Check if credentials exist
- Load saved credentials
- Clear credentials (factory reset)

## Usage

```cpp
#include "PreferencesManager.h"

PreferencesManager prefs;

void setup() {
    // Initialize
    prefs.init();
    
    // Check if credentials exist
    if (prefs.hasCredentials()) {
        String ssid = prefs.loadSSID();
        String password = prefs.loadPassword();
        // Use credentials...
    }
    
    // Save new credentials
    prefs.saveCredentials("MyNetwork", "MyPassword");
    
    // Clear credentials
    prefs.clearCredentials();
}
```

## Methods
- `bool init()` - Initialize preferences namespace
- `bool hasCredentials()` - Check if both SSID and password are stored
- `void saveCredentials(ssid, password)` - Save WiFi credentials
- `String loadSSID()` - Load saved SSID
- `String loadPassword()` - Load saved password
- `void clearCredentials()` - Clear all stored credentials
- `void printSettings()` - Print current settings to Serial
