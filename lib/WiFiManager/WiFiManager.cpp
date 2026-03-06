#include "WiFiManager.h"

WiFiManager::WiFiManager() 
    : apActive(false),
      currentSSID("") {
}

void WiFiManager::init() {
    Serial.println("Initializing WiFi Manager...");
    
    // Set WiFi mode to off initially
    WiFi.mode(WIFI_OFF);
    delay(100);
    
    Serial.println("WiFi Manager initialized");
}

bool WiFiManager::startAccessPoint(const String& ssid, const String& password) {
    Serial.println("\n=== Starting WiFi Access Point ===");
    Serial.print("SSID: ");
    Serial.println(ssid);
    
    // Validate inputs
    if (ssid.length() == 0 || ssid.length() > 32) {
        Serial.println("ERROR: Invalid SSID length (must be 1-32 characters)");
        return false;
    }
    
    if (password.length() > 0 && password.length() < 8) {
        Serial.println("ERROR: Password too short (minimum 8 characters for WPA2)");
        return false;
    }
    
    if (password.length() > 64) {
        Serial.println("ERROR: Password too long (maximum 64 characters)");
        return false;
    }
    
    // Stop any existing AP
    if (apActive) {
        stopAccessPoint();
        delay(100);
    }
    
    // Set WiFi mode to AP
    WiFi.mode(WIFI_AP);
    delay(100);
    
    // Start Access Point
    bool success = WiFi.softAP(
        ssid.c_str(),
        password.length() > 0 ? password.c_str() : nullptr,
        AP_CHANNEL,
        AP_HIDDEN,
        AP_MAX_CLIENTS
    );
    
    if (success) {
        apActive = true;
        currentSSID = ssid;
        
        IPAddress ip = WiFi.softAPIP();
        Serial.println("Access Point started successfully!");
        Serial.print("IP address: ");
        Serial.println(ip);
        Serial.print("Channel: ");
        Serial.println(AP_CHANNEL);
        Serial.print("Max clients: ");
        Serial.println(AP_MAX_CLIENTS);
        Serial.println("==================================\n");
        
        return true;
    } else {
        Serial.println("ERROR: Failed to start Access Point!");
        apActive = false;
        return false;
    }
}

void WiFiManager::stopAccessPoint() {
    if (!apActive) {
        return;
    }
    
    Serial.println("Stopping WiFi Access Point...");
    
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    delay(100);
    
    apActive = false;
    currentSSID = "";
    
    Serial.println("Access Point stopped");
}

bool WiFiManager::isAPActive() {
    return apActive;
}

int WiFiManager::getConnectedClients() {
    if (!apActive) {
        return 0;
    }
    
    return WiFi.softAPgetStationNum();
}

String WiFiManager::getAPSSID() {
    return currentSSID;
}

String WiFiManager::getAPIP() {
    if (!apActive) {
        return "0.0.0.0";
    }
    
    return WiFi.softAPIP().toString();
}
