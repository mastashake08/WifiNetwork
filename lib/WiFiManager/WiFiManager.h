#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

/**
 * WiFiManager - WiFi Access Point management
 * 
 * Creates and manages a WiFi Access Point with configured credentials
 * Monitors connected clients and provides AP status information
 */
class WiFiManager {
public:
    WiFiManager();
    
    /**
     * Initialize WiFi manager
     */
    void init();
    
    /**
     * Start WiFi Access Point
     * @param ssid Network name (1-32 characters)
     * @param password Network password (8-64 characters, empty for open network)
     * @return true if AP started successfully
     */
    bool startAccessPoint(const String& ssid, const String& password);
    
    /**
     * Stop WiFi Access Point
     */
    void stopAccessPoint();
    
    /**
     * Check if AP is currently active
     * @return true if AP is running
     */
    bool isAPActive();
    
    /**
     * Get number of connected clients
     * @return Number of stations connected to AP
     */
    int getConnectedClients();
    
    /**
     * Get current AP SSID
     * @return SSID string
     */
    String getAPSSID();
    
    /**
     * Get AP IP address
     * @return IP address as string
     */
    String getAPIP();

private:
    bool apActive;
    String currentSSID;
    
    // AP Configuration
    static const uint8_t AP_CHANNEL = 1;
    static const uint8_t AP_MAX_CLIENTS = 4;
    static const bool AP_HIDDEN = false;
};

#endif // WIFI_MANAGER_H
