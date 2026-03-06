#ifndef PREFERENCES_MANAGER_H
#define PREFERENCES_MANAGER_H

#include <Arduino.h>
#include <Preferences.h>

/**
 * PreferencesManager - Persistent WiFi credential storage
 * 
 * Manages storage and retrieval of WiFi credentials using ESP32 NVS (Preferences)
 * Credentials persist across reboots and power cycles
 */
class PreferencesManager {
public:
    PreferencesManager();
    
    /**
     * Initialize preferences namespace
     * @return true if successful
     */
    bool init();
    
    /**
     * Check if WiFi credentials are stored
     * @return true if both SSID and password exist
     */
    bool hasCredentials();
    
    /**
     * Save WiFi credentials to persistent storage
     * @param ssid WiFi network name (1-32 characters)
     * @param password WiFi password (8-64 characters)
     */
    void saveCredentials(const String& ssid, const String& password);
    
    /**
     * Load saved WiFi SSID
     * @return SSID string, empty if not found
     */
    String loadSSID();
    
    /**
     * Load saved WiFi password
     * @return Password string, empty if not found
     */
    String loadPassword();
    
    /**
     * Clear all stored credentials (factory reset)
     */
    void clearCredentials();
    
    /**
     * Print current settings to Serial (for debugging)
     */
    void printSettings();

private:
    Preferences preferences;
    static const char* NAMESPACE;
    static const char* KEY_SSID;
    static const char* KEY_PASSWORD;
};

#endif // PREFERENCES_MANAGER_H
