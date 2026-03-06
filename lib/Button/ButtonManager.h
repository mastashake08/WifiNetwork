#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <Arduino.h>

/**
 * ButtonManager - PRG button handling with debouncing
 * 
 * Detects button presses on the PRG button (GPIO 0)
 * Provides callback mechanism for button press events
 */
class ButtonManager {
public:
    ButtonManager();
    
    /**
     * Initialize button GPIO
     */
    void init();
    
    /**
     * Update button state - must be called frequently in loop()
     */
    void update();
    
    /**
     * Set callback for button press events
     * @param callback Function to call when button is pressed
     */
    void setButtonPressCallback(void (*callback)());
    
private:
    static const uint8_t BUTTON_PIN = 0;  // PRG button on Heltec V3
    static const unsigned long DEBOUNCE_DELAY = 50;  // 50ms debounce
    
    bool lastButtonState;
    bool currentButtonState;
    unsigned long lastDebounceTime;
    void (*buttonPressCallback)();
    
    bool readDebouncedButton();
};

#endif // BUTTON_MANAGER_H
