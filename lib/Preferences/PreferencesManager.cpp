#include "PreferencesManager.h"

const char* PreferencesManager::NAMESPACE = "wifinetwork";
const char* PreferencesManager::KEY_SSID = "ssid";
const char* PreferencesManager::KEY_PASSWORD = "password";

PreferencesManager::PreferencesManager() {
}

bool PreferencesManager::init() {
    Serial.println("Initializing Preferences Manager...");
    
    // Test if we can open the namespace
    if (!preferences.begin(NAMESPACE, true)) {  // true = read-only for test
        Serial.println("ERROR: Failed to open preferences namespace");
        preferences.end();
        return false;
    }
    
    preferences.end();
    Serial.println("Preferences Manager initialized");
    return true;
}

bool PreferencesManager::hasCredentials() {
    preferences.begin(NAMESPACE, true);  // true = read-only
    
    bool hasSSID = preferences.isKey(KEY_SSID);
    bool hasPassword = preferences.isKey(KEY_PASSWORD);
    
    preferences.end();
    
    return hasSSID && hasPassword;
}

void PreferencesManager::saveCredentials(const String& ssid, const String& password) {
    Serial.println("Saving WiFi credentials to Preferences...");
    Serial.print("SSID: ");
    Serial.println(ssid);
    Serial.println("Password: [hidden]");
    
    preferences.begin(NAMESPACE, false);  // false = read/write
    
    preferences.putString(KEY_SSID, ssid);
    preferences.putString(KEY_PASSWORD, password);
    
    preferences.end();
    
    Serial.println("Credentials saved successfully");
}

String PreferencesManager::loadSSID() {
    preferences.begin(NAMESPACE, true);  // true = read-only
    String ssid = preferences.getString(KEY_SSID, "");
    preferences.end();
    
    return ssid;
}

String PreferencesManager::loadPassword() {
    preferences.begin(NAMESPACE, true);  // true = read-only
    String password = preferences.getString(KEY_PASSWORD, "");
    preferences.end();
    
    return password;
}

void PreferencesManager::clearCredentials() {
    Serial.println("Clearing WiFi credentials...");
    
    preferences.begin(NAMESPACE, false);  // false = read/write
    preferences.remove(KEY_SSID);
    preferences.remove(KEY_PASSWORD);
    preferences.end();
    
    Serial.println("Credentials cleared");
}

void PreferencesManager::printSettings() {
    Serial.println("\n=== Preferences Settings ===");
    
    if (hasCredentials()) {
        String ssid = loadSSID();
        Serial.print("Stored SSID: ");
        Serial.println(ssid);
        Serial.println("Stored Password: [exists]");
    } else {
        Serial.println("No credentials stored");
    }
    
    Serial.println("============================\n");
}
