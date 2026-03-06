# ButtonManager

Handles PRG button input with debouncing for the Heltec WiFi LoRA 32 V3.

## Features
- Debounced button reading (50ms)
- Callback support for button press events
- PRG button (GPIO 0) support

## Usage

```cpp
#include "ButtonManager.h"

ButtonManager button;

void onButtonPress() {
    Serial.println("Button pressed!");
    // Handle button press...
}

void setup() {
    button.init();
    button.setButtonPressCallback(onButtonPress);
}

void loop() {
    button.update();  // Must be called frequently
    delay(10);
}
```

## Methods
- `void init()` - Initialize button GPIO
- `void update()` - Update button state (call in loop)
- `void setButtonPressCallback(callback)` - Set button press callback

## Configuration
- Button Pin: GPIO 0 (PRG button)
- Debounce: 50ms
- Active: LOW (due to INPUT_PULLUP)
