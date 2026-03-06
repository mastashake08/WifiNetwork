#include "ButtonManager.h"

ButtonManager::ButtonManager() 
    : lastButtonState(HIGH),
      currentButtonState(HIGH),
      lastDebounceTime(0),
      buttonPressCallback(nullptr) {
}

void ButtonManager::init() {
    Serial.println("Initializing Button Manager...");
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    // Read initial state
    currentButtonState = digitalRead(BUTTON_PIN);
    lastButtonState = currentButtonState;
    
    Serial.println("Button Manager initialized (PRG button on GPIO 0)");
}

void ButtonManager::update() {
    bool reading = digitalRead(BUTTON_PIN);
    
    // Check if button state changed
    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }
    
    // If enough time has passed, consider it a valid state change
    if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
        // If state actually changed
        if (reading != currentButtonState) {
            currentButtonState = reading;
            
            // Button was pressed (LOW = pressed due to INPUT_PULLUP)
            if (currentButtonState == LOW) {
                Serial.println("Button pressed!");
                
                // Call callback if set
                if (buttonPressCallback != nullptr) {
                    buttonPressCallback();
                }
            }
        }
    }
    
    lastButtonState = reading;
}

void ButtonManager::setButtonPressCallback(void (*callback)()) {
    buttonPressCallback = callback;
    Serial.println("Button press callback set");
}

bool ButtonManager::readDebouncedButton() {
    return currentButtonState == LOW;
}
