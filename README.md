# WiFiNetwork

WiFi Access Point application for Heltec WiFi LoRA 32 V3 with BLE configuration interface.

## Overview

This application creates a WiFi Access Point that can be configured via Bluetooth Low Energy (BLE). The PRG button toggles between BLE configuration mode and AP mode.

**Features:**
- 📱 BLE configuration interface for WiFi credentials
- 🌐 WiFi Access Point with custom SSID/password
- 💾 Persistent credential storage (survives reboots)
- 🖥️ OLED display showing status and client info
- 🔘 PRG button to toggle modes
- 🏭 Factory return support

## Hardware

**Board:** Heltec WiFi LoRA 32 V3
- **MCU:** ESP32-S3FN8
- **Display:** 0.96" OLED (128x64) SSD1306
- **WiFi:** Built-in ESP32-S3
- **BLE:** Built-in ESP32-S3

## How It Works

### Boot Behavior
1. Check for factory return (hold PRG or 3 rapid resets)
2. Check if WiFi credentials are stored in Preferences
3. If credentials exist → Start in **AP Mode**
4. If no credentials → Start in **BLE Mode**

### BLE Configuration Mode
- BLE server advertises as "WiFiNetwork"
- Mobile app can connect and configure:
  - WiFi SSID (1-32 characters)
  - WiFi Password (8-64 characters)
- Credentials are saved to NVS storage
- Automatically switches to AP mode after configuration

### Access Point Mode
- Creates WiFi AP with configured credentials
- Displays:
  - SSID
  - IP address (default: 192.168.4.1)
  - Connected client count (max 4)
- Press PRG button to return to BLE mode

### Mode Switching
**Press PRG button** to toggle:
- AP Mode → BLE Mode (configure new credentials)
- BLE Mode → AP Mode (if credentials exist)

## Building and Uploading

```bash
# Build
platformio run

# Upload
platformio run --target upload

# Monitor serial output
platformio device monitor
```

## BLE Configuration

### Using nRF Connect or LightBlue App

1. **Scan** for "WiFiNetwork" device
2. **Connect** to device
3. Find **WiFi Config Service**:
   - Service UUID: `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
4. **Write SSID**:
   - Characteristic UUID: `beb5483e-36e1-4688-b7f5-ea07361b26a8`
   - Write your network name as text
5. **Write Password**:
   - Characteristic UUID: `beb5483f-36e1-4688-b7f5-ea07361b26a8`
   - Write your password as text
6. Device automatically saves and switches to AP mode

## Project Structure

```
WifiNetwork/
├── src/
│   └── main.cpp              # Main orchestration
├── lib/
│   ├── WiFiManager/          # WiFi AP management
│   ├── BLEConfig/            # BLE configuration interface
│   ├── Display/              # OLED display management
│   ├── Preferences/          # NVS credential storage
│   ├── Button/               # PRG button handling
│   └── FactoryReturn/        # Factory reset support
├── platformio.ini            # PlatformIO configuration
└── .github/
    └── copilot-instructions.md
```

## Module Architecture

Each module is self-contained with clear interfaces:

- **WiFiManager**: Creates and manages WiFi Access Point
- **BLEConfigManager**: Handles BLE server and credential reception
- **DisplayManager**: Shows status on OLED display
- **PreferencesManager**: Stores/loads credentials persistently
- **ButtonManager**: Detects PRG button presses with debouncing

See individual module README files for detailed API documentation.

## Display Screens

### Boot Screen
```
    WiFiNetwork
   Initializing...
```

### BLE Mode
```
BLE Config Mode
─────────────────────
Status: Waiting
Use BLE app to
configure WiFi
─────────────────────
Press PRG to cancel
```

### AP Mode
```
WiFi Access Point
─────────────────────
SSID: MyNetwork
IP: 192.168.4.1
Clients: 2/4
─────────────────────
Press PRG for config
```

## Factory Reset

To return to factory menu:
1. Hold PRG button during boot, OR
2. Reset device 3 times quickly (within 10 seconds)

## Configuration

**WiFi AP Settings** (in `WiFiManager.h`):
```cpp
#define AP_CHANNEL      1       // WiFi channel
#define AP_MAX_CLIENTS  4       // Max concurrent clients
#define AP_HIDDEN       false   // Broadcast SSID
```

**Button** (in `ButtonManager.h`):
```cpp
#define BUTTON_PIN      0       // PRG button GPIO
#define DEBOUNCE_DELAY  50      // 50ms debounce
```

## Troubleshooting

**Display not working?**
- Ensure `pinMode(36, OUTPUT); digitalWrite(36, LOW)` called BEFORE `heltec_setup()`
- Ensure `heltec_loop()` called in main loop

**Can't connect to BLE?**
- Check BLE is enabled in iOS/Android settings
- Device name: "WiFiNetwork"
- Make sure you're in BLE mode (not AP mode)

**AP not starting?**
- Check SSID length (1-32 chars)
- Check password length (8-64 chars or empty)
- Serial monitor shows detailed error messages

**Credentials not persisting?**
- Check NVS partition in partition table
- Try clearing and re-saving credentials

## Serial Commands

The application outputs detailed logs via Serial (115200 baud):
- Startup information
- Mode transitions
- BLE connections
- WiFi AP status
- Client connections
- Errors and warnings

## License

See project LICENSE file.

## Credits

Built for Heltec WiFi LoRA 32 V3 using:
- [heltec_unofficial](https://github.com/ropg/heltec_esp32_lora_v3) library
- ESP32 Arduino framework
- PlatformIO build system
