/**
 * WiFiNetwork - WiFi Access Point with BLE Configuration
 * 
 * Main application that orchestrates:
 * - BLE: Configure WiFi SSID/Password via Bluetooth
 * - WiFi: Create Access Point with configured credentials
 * - Display: Show status and connection info on OLED
 * - Button: Toggle between BLE config and AP modes
 * - Preferences: Persist credentials across reboots
 * 
 * Hardware: Heltec WiFi LoRA 32 V3
 */

#include <Arduino.h>
#include <heltec_unofficial.h>
#include "FactoryReturn.h"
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

// Update intervals
unsigned long lastDisplayUpdate = 0;
const unsigned long DISPLAY_UPDATE_INTERVAL = 1000;  // Update display every 1 second

/**
 * Callback: Button pressed - toggle between modes
 */
void onButtonPress() {
    Serial.println("\n=== PRG Button Pressed ===");
    
    if (currentMode == AP_MODE) {
        // Switch from AP to BLE mode
        Serial.println("Switching from AP mode to BLE mode");
        
        // Stop AP
        wifiManager.stopAccessPoint();
        
        // Start BLE
        bleConfigManager.start();
        displayManager.showBLEMode(false);
        
        currentMode = BLE_MODE;
        Serial.println("Now in BLE Configuration Mode");
    } 
    else if (currentMode == BLE_MODE) {
        // Switch from BLE to AP mode (if credentials exist)
        Serial.println("Switching from BLE mode to AP mode");
        
        // Stop BLE
        bleConfigManager.stop();
        
        // Start AP if credentials exist
        if (preferencesManager.hasCredentials()) {
            String ssid = preferencesManager.loadSSID();
            String password = preferencesManager.loadPassword();
            
            if (wifiManager.startAccessPoint(ssid, password)) {
                displayManager.showAPMode(ssid, wifiManager.getAPIP(), 0);
                currentMode = AP_MODE;
                Serial.println("Now in Access Point Mode");
            } else {
                displayManager.showError("Failed to start AP");
                delay(2000);
                displayManager.showBLEMode(false);
                bleConfigManager.start();
                Serial.println("AP failed, staying in BLE mode");
            }
        } else {
            // No credentials - stay in BLE mode
            displayManager.showError("No credentials saved");
            delay(2000);
            displayManager.showBLEMode(false);
            bleConfigManager.start();
            Serial.println("No credentials, staying in BLE mode");
        }
    }
    
    Serial.println("=========================\n");
}

/**
 * Callback: WiFi credentials received via BLE
 */
void onCredentialsReceived(const String& ssid, const String& password) {
    Serial.println("\n=== WiFi Credentials Received ===");
    Serial.print("SSID: ");
    Serial.println(ssid);
    Serial.println("Password: [hidden]");
    
    // Show saving message
    displayManager.showSavingCredentials();
    
    // Save to Preferences
    preferencesManager.saveCredentials(ssid, password);
    
    delay(1000);  // Let user see the message
    
    // Stop BLE
    bleConfigManager.stop();
    
    // Start AP with new credentials
    if (wifiManager.startAccessPoint(ssid, password)) {
        displayManager.showAPMode(ssid, wifiManager.getAPIP(), 0);
        currentMode = AP_MODE;
        Serial.println("Switched to Access Point Mode");
    } else {
        displayManager.showError("Failed to start AP");
        delay(2000);
        displayManager.showBLEMode(false);
        bleConfigManager.start();
        currentMode = BLE_MODE;
        Serial.println("AP failed, returning to BLE mode");
    }
    
    Serial.println("=================================\n");
}

void setup() {
    // Check for factory return
    checkFactoryReturn();
    
    // Initialize Serial
    Serial.begin(115200);
    delay(100);
    Serial.println("\n\n====================================");
    Serial.println("      WiFiNetwork Starting...      ");
    Serial.println("====================================");
    
    // CRITICAL: Power on display BEFORE heltec_setup()
    pinMode(VEXT_CTRL, OUTPUT);
    digitalWrite(VEXT_CTRL, LOW);  // LOW = ON
    delay(100);
    
    // Initialize Heltec hardware
    Serial.println("Initializing Heltec hardware...");
    heltec_setup();
    Serial.println("Heltec hardware initialized");
    
    // Initialize Display Manager
    displayManager.init();
    displayManager.showBootScreen();
    delay(2000);
    
    // Initialize Preferences Manager
    if (!preferencesManager.init()) {
        Serial.println("ERROR: Preferences initialization failed!");
        displayManager.showError("Preferences init failed");
        delay(3000);
    }
    
    // Print current settings
    preferencesManager.printSettings();
    
    // Initialize Button Manager
    buttonManager.init();
    buttonManager.setButtonPressCallback(onButtonPress);
    Serial.println("Button callback set (PRG button to toggle modes)");
    
    // Initialize WiFi Manager
    wifiManager.init();
    
    // Initialize BLE Config Manager
    if (!bleConfigManager.init("WiFiNetwork")) {
        Serial.println("ERROR: BLE initialization failed!");
        displayManager.showError("BLE init failed");
        delay(3000);
    }
    bleConfigManager.setCredentialsCallback(onCredentialsReceived);
    
    // Determine initial mode based on stored credentials
    Serial.println("\n=== Determining Initial Mode ===");
    
    if (preferencesManager.hasCredentials()) {
        // Credentials exist - start in AP mode
        Serial.println("Credentials found - starting in AP mode");
        
        String ssid = preferencesManager.loadSSID();
        String password = preferencesManager.loadPassword();
        
        if (wifiManager.startAccessPoint(ssid, password)) {
            displayManager.showAPMode(ssid, wifiManager.getAPIP(), 0);
            currentMode = AP_MODE;
            Serial.println("Started in Access Point Mode");
        } else {
            Serial.println("ERROR: Failed to start AP, falling back to BLE mode");
            displayManager.showError("AP failed - BLE mode");
            delay(2000);
            
            bleConfigManager.start();
            displayManager.showBLEMode(false);
            currentMode = BLE_MODE;
        }
    } else {
        // No credentials - start in BLE mode
        Serial.println("No credentials found - starting in BLE mode");
        bleConfigManager.start();
        displayManager.showBLEMode(false);
        currentMode = BLE_MODE;
    }
    
    Serial.println("================================\n");
    Serial.println("====================================");
    Serial.println("     WiFiNetwork Ready!            ");
    Serial.println("====================================");
    Serial.println("Press PRG button to toggle modes");
    Serial.println();
}

void loop() {
    // CRITICAL: Call heltec_loop() to keep hardware working
    heltec_loop();
    
    // Update button manager
    buttonManager.update();
    
    // Update display periodically based on current mode
    if (millis() - lastDisplayUpdate > DISPLAY_UPDATE_INTERVAL) {
        if (currentMode == AP_MODE) {
            // Update AP display with current client count
            int clients = wifiManager.getConnectedClients();
            displayManager.showAPMode(
                wifiManager.getAPSSID(),
                wifiManager.getAPIP(),
                clients
            );
        } else if (currentMode == BLE_MODE) {
            // Update BLE display with connection status
            displayManager.showBLEMode(bleConfigManager.isConnected());
        }
        
        lastDisplayUpdate = millis();
    }
    
    delay(10);
}
