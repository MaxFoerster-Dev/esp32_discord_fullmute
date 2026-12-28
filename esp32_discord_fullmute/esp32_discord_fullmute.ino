#include <BleKeyboard.h>

// Bluetooth name, manufacturer, and battery level
BleKeyboard bleKeyboard("ESP32_MuteKey", "Espressif", 100);

const int bootButton = 0; // BOOT button (GPIO 0)
const int ledPin = 2;     // Built-in LED (GPIO 2)

// Variables for clean debouncing without blocking delay()
bool isMuted = false;
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40; // 40 ms debounce time

// Timer for LED connection blinking
unsigned long previousBlinkMillis = 0;
bool blinkState = false;

void setup() {
  pinMode(bootButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  bleKeyboard.begin();
}

void loop() {
  // 1. Check connection status
  if (!bleKeyboard.isConnected()) {
    // Slow blinking (every 800 ms) while Bluetooth is not connected
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkMillis >= 800) {
      previousBlinkMillis = currentMillis;
      blinkState = !blinkState;
      digitalWrite(ledPin, blinkState ? HIGH : LOW);
    }
    
    // Reset mute status if connection was lost
    isMuted = false;
    delay(10);
    return;
  }

  // Safely turn off LED when newly connected and not muted
  if (!isMuted && digitalRead(ledPin) == HIGH) {
    digitalWrite(ledPin, LOW);
  }

  // 2. Read button status with timestamp debouncing
  int reading = digitalRead(bootButton);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      // Trigger only when the button is pressed (HIGH -> LOW)
      if (buttonState == LOW) {
        isMuted = !isMuted;
        digitalWrite(ledPin, isMuted ? HIGH : LOW);

        // Send Ctrl + Alt + M keyboard shortcut
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_LEFT_ALT);
        bleKeyboard.press('m');
        delay(60); // Enough time for GNOME/Wayland to register
        bleKeyboard.releaseAll();
      }
    }
  }

  lastButtonState = reading;
  delay(5); // Relieves CPU and keeps the Bluetooth stack stable
}
