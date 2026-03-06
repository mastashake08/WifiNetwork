#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <SSD1306Wire.h>

// Forward declaration - display object is defined in heltec_unofficial.h
// and included only in main.cpp to avoid multiple definitions
extern SSD1306Wire display;

/**
 * DisplayManager - OLED display interface
 * 
 * Manages display output showing application status, WiFi info, BLE status
 * Uses the heltec_unofficial library's display object (SSD1306Wire)
 */
class DisplayManager {
public:
    DisplayManager();
    
    /**
     * Initialize display settings (after heltec_setup() is called)
     */
    void init();
    
    /**
     * Show boot/startup screen
     */
    void showBootScreen();
    
    /**
     * Show BLE configuration mode screen
     * @param connected true if BLE client is connected
     */
    void showBLEMode(bool connected);
    
    /**
     * Show Access Point mode screen
     * @param ssid AP network name
     * @param ip AP IP address
     * @param clients Number of connected clients
     */
    void showAPMode(const String& ssid, const String& ip, int clients);
    
    /**
     * Show "Saving credentials" message
     */
    void showSavingCredentials();
    
    /**
     * Show error message
     * @param message Error message to display
     */
    void showError(const String& message);
    
private:
    unsigned long lastUpdateTime;
    static const unsigned long UPDATE_INTERVAL = 1000;  // Update every 1 second
};

#endif // DISPLAY_MANAGER_H
