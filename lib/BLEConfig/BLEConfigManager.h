#ifndef BLE_CONFIG_MANAGER_H
#define BLE_CONFIG_MANAGER_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

/**
 * BLEConfigManager - BLE configuration interface
 * 
 * Provides BLE service for receiving WiFi credentials
 * Allows mobile app to configure SSID and Password via BLE characteristics
 */
class BLEConfigManager {
public:
    BLEConfigManager();
    
    /**
     * Initialize BLE with device name
     * @param deviceName BLE device name (default: "WiFiNetwork")
     * @return true if successful
     */
    bool init(const String& deviceName = "WiFiNetwork");
    
    /**
     * Start BLE advertising
     */
    void start();
    
    /**
     * Stop BLE and clean up
     */
    void stop();
    
    /**
     * Check if BLE client is connected
     * @return true if client connected
     */
    bool isConnected();
    
    /**
     * Set callback for when credentials are received
     * @param callback Function called with (ssid, password)
     */
    void setCredentialsCallback(void (*callback)(const String& ssid, const String& password));

private:
    // BLE Service and Characteristic UUIDs
    static const char* SERVICE_UUID;
    static const char* SSID_CHAR_UUID;
    static const char* PASSWORD_CHAR_UUID;
    
    BLEServer* pServer;
    BLECharacteristic* pSSIDCharacteristic;
    BLECharacteristic* pPasswordCharacteristic;
    
    bool deviceConnected;
    String receivedSSID;
    String receivedPassword;
    String deviceName;
    
    void (*credentialsCallback)(const String& ssid, const String& password);
    
    // Server callbacks (nested class)
    class ServerCallbacks;
    
    // Characteristic callbacks (nested class)
    class CharacteristicCallbacks;
    
    friend class ServerCallbacks;
    friend class CharacteristicCallbacks;
};

#endif // BLE_CONFIG_MANAGER_H
