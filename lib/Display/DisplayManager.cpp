#include "DisplayManager.h"

DisplayManager::DisplayManager() 
    : lastUpdateTime(0) {
}

void DisplayManager::init() {
    Serial.println("Initializing Display Manager...");
    
    // Configure display settings
    display.setTextAlignment(TEXT_ALIGN_LEFT);
    display.setFont(ArialMT_Plain_10);
    
    Serial.println("Display Manager initialized");
}

void DisplayManager::showBootScreen() {
    display.clear();
    
    // Title
    display.setFont(ArialMT_Plain_16);
    int width = display.getStringWidth("WiFiNetwork");
    int x = (128 - width) / 2;
    display.drawString(x, 15, "WiFiNetwork");
    
    // Subtitle
    display.setFont(ArialMT_Plain_10);
    String subtitle = "Initializing...";
    width = display.getStringWidth(subtitle);
    x = (128 - width) / 2;
    display.drawString(x, 40, subtitle);
    
    display.display();
}

void DisplayManager::showBLEMode(bool connected) {
    display.clear();
    display.setFont(ArialMT_Plain_10);
    
    // Header
    display.drawString(0, 0, "BLE Config Mode");
    display.drawHorizontalLine(0, 12, 128);
    
    // Connection status
    if (connected) {
        display.drawString(0, 16, "Status: Connected");
        display.drawString(0, 28, "Waiting for WiFi");
        display.drawString(0, 40, "credentials...");
    } else {
        display.drawString(0, 16, "Status: Waiting");
        display.drawString(0, 28, "Use BLE app to");
        display.drawString(0, 40, "configure WiFi");
    }
    
    // Instructions
    display.drawHorizontalLine(0, 52, 128);
    display.drawString(0, 54, "Press PRG to cancel");
    
    display.display();
}

void DisplayManager::showAPMode(const String& ssid, const String& ip, int clients) {
    display.clear();
    display.setFont(ArialMT_Plain_10);
    
    // Header
    display.drawString(0, 0, "WiFi Access Point");
    display.drawHorizontalLine(0, 12, 128);
    
    // SSID (truncate if too long)
    String displaySSID = "SSID: " + ssid;
    if (displaySSID.length() > 21) {
        displaySSID = displaySSID.substring(0, 18) + "...";
    }
    display.drawString(0, 16, displaySSID);
    
    // IP Address
    display.drawString(0, 28, "IP: " + ip);
    
    // Connected clients
    String clientStr = "Clients: " + String(clients) + "/4";
    display.drawString(0, 40, clientStr);
    
    // Instructions
    display.drawHorizontalLine(0, 52, 128);
    display.drawString(0, 54, "Press PRG for config");
    
    display.display();
}

void DisplayManager::showSavingCredentials() {
    display.clear();
    display.setFont(ArialMT_Plain_16);
    
    String msg = "Saving...";
    int width = display.getStringWidth(msg);
    int x = (128 - width) / 2;
    display.drawString(x, 24, msg);
    
    display.display();
}

void DisplayManager::showError(const String& message) {
    display.clear();
    display.setFont(ArialMT_Plain_10);
    
    // Error header
    display.drawString(0, 0, "ERROR");
    display.drawHorizontalLine(0, 12, 128);
    
    // Error message (word wrap)
    int y = 20;
    int maxCharsPerLine = 21;
    int startIndex = 0;
    
    while (startIndex < message.length()) {
        String line = message.substring(startIndex, min(startIndex + maxCharsPerLine, (int)message.length()));
        display.drawString(0, y, line);
        y += 12;
        startIndex += maxCharsPerLine;
        
        if (y > 52) break;  // Don't overflow screen
    }
    
    display.display();
}
