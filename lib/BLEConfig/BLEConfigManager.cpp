#include "BLEConfigManager.h"

// UUIDs for BLE service and characteristics
const char* BLEConfigManager::SERVICE_UUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b";
const char* BLEConfigManager::SSID_CHAR_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8";
const char* BLEConfigManager::PASSWORD_CHAR_UUID = "beb5483f-36e1-4688-b7f5-ea07361b26a8";

// Server callbacks for connection/disconnection events
class BLEConfigManager::ServerCallbacks : public BLEServerCallbacks {
private:
    BLEConfigManager* manager;
    
public:
    ServerCallbacks(BLEConfigManager* mgr) : manager(mgr) {}
    
    void onConnect(BLEServer* pServer) {
        manager->deviceConnected = true;
        Serial.println("BLE Client connected");
    }
    
    void onDisconnect(BLEServer* pServer) {
        manager->deviceConnected = false;
        Serial.println("BLE Client disconnected");
        
        // Restart advertising
        BLEDevice::startAdvertising();
        Serial.println("BLE Advertising restarted");
    }
};

// Characteristic callbacks for write events
class BLEConfigManager::CharacteristicCallbacks : public BLECharacteristicCallbacks {
public:
    enum CharType { SSID, PASSWORD };
    
    CharacteristicCallbacks(BLEConfigManager* mgr, CharType type) 
        : manager(mgr), charType(type) {}
    
private:
    BLEConfigManager* manager;
    CharType charType;
    
    void onWrite(BLECharacteristic *pCharacteristic) {
        std::string stdValue = pCharacteristic->getValue();
        String value = String(stdValue.c_str());
        
        if (value.length() > 0) {
            if (charType == SSID) {
                manager->receivedSSID = value;
                Serial.print("Received SSID via BLE: ");
                Serial.println(value);
                
                // If both SSID and password received, trigger callback
                if (manager->receivedPassword.length() > 0 && manager->credentialsCallback != nullptr) {
                    Serial.println("Both credentials received, triggering callback");
                    manager->credentialsCallback(manager->receivedSSID, manager->receivedPassword);
                    
                    // Clear for next configuration
                    manager->receivedSSID = "";
                    manager->receivedPassword = "";
                }
            } else if (charType == PASSWORD) {
                manager->receivedPassword = value;
                Serial.println("Received Password via BLE: [hidden]");
                
                // If both SSID and password received, trigger callback
                if (manager->receivedSSID.length() > 0 && manager->credentialsCallback != nullptr) {
                    Serial.println("Both credentials received, triggering callback");
                    manager->credentialsCallback(manager->receivedSSID, manager->receivedPassword);
                    
                    // Clear for next configuration
                    manager->receivedSSID = "";
                    manager->receivedPassword = "";
                }
            }
        }
    }
};

BLEConfigManager::BLEConfigManager() 
    : pServer(nullptr),
      pSSIDCharacteristic(nullptr),
      pPasswordCharacteristic(nullptr),
      deviceConnected(false),
      receivedSSID(""),
      receivedPassword(""),
      deviceName("WiFiNetwork"),
      credentialsCallback(nullptr) {
}

bool BLEConfigManager::init(const String& deviceName) {
    Serial.println("Initializing BLE Config Manager...");
    
    this->deviceName = deviceName;
    
    // Initialize BLE Device
    BLEDevice::init(deviceName.c_str());
    Serial.print("BLE Device Name: ");
    Serial.println(deviceName);
    
    // Create BLE Server
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks(this));
    
    // Create BLE Service
    BLEService *pService = pServer->createService(SERVICE_UUID);
    
    // Create SSID Characteristic
    pSSIDCharacteristic = pService->createCharacteristic(
        SSID_CHAR_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pSSIDCharacteristic->setCallbacks(new CharacteristicCallbacks(this, CharacteristicCallbacks::SSID));
    
    // Create Password Characteristic
    pPasswordCharacteristic = pService->createCharacteristic(
        PASSWORD_CHAR_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pPasswordCharacteristic->setCallbacks(new CharacteristicCallbacks(this, CharacteristicCallbacks::PASSWORD));
    
    // Start service
    pService->start();
    
    Serial.println("BLE Config Manager initialized");
    Serial.println("Service UUID: " + String(SERVICE_UUID));
    Serial.println("SSID Char UUID: " + String(SSID_CHAR_UUID));
    Serial.println("Password Char UUID: " + String(PASSWORD_CHAR_UUID));
    
    return true;
}

void BLEConfigManager::start() {
    Serial.println("Starting BLE advertising...");
    
    // Start advertising
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);
    pAdvertising->setMinPreferred(0x12);
    
    BLEDevice::startAdvertising();
    
    Serial.println("BLE advertising started");
    Serial.println("Waiting for BLE client connection...");
}

void BLEConfigManager::stop() {
    Serial.println("Stopping BLE...");
    
    if (deviceConnected) {
        // Disconnect any connected clients
        pServer->disconnect(pServer->getConnId());
        delay(100);
    }
    
    // Stop advertising
    BLEDevice::getAdvertising()->stop();
    
    // Deinitialize BLE
    BLEDevice::deinit(true);
    
    deviceConnected = false;
    receivedSSID = "";
    receivedPassword = "";
    
    Serial.println("BLE stopped");
}

bool BLEConfigManager::isConnected() {
    return deviceConnected;
}

void BLEConfigManager::setCredentialsCallback(void (*callback)(const String& ssid, const String& password)) {
    credentialsCallback = callback;
    Serial.println("Credentials callback set");
}
