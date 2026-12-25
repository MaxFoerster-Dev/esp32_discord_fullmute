#include <BleKeyboard.h>

// Bluetooth-Name, Hersteller und Akkustand
BleKeyboard bleKeyboard("ESP32_MuteKey", "Espressif", 100);

const int bootButton = 0; // BOOT-Knopf (GPIO 0)
const int ledPin = 2;     // Eingebaute LED (GPIO 2)

// Variablen für sauberes Entprellen ohne blockierendes delay()
bool isMuted = false;
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40; // 40 ms Entprellzeit

// Timer für Verbindungs-Blinken der LED
unsigned long previousBlinkMillis = 0;
bool blinkState = false;

void setup() {
  pinMode(bootButton, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  bleKeyboard.begin();
}

void loop() {
  // 1. Verbindungsstatus prüfen
  if (!bleKeyboard.isConnected()) {
    // Langsames Blinken (alle 800 ms), solange Bluetooth nicht verbunden ist
    unsigned long currentMillis = millis();
    if (currentMillis - previousBlinkMillis >= 800) {
      previousBlinkMillis = currentMillis;
      blinkState = !blinkState;
      digitalWrite(ledPin, blinkState ? HIGH : LOW);
    }
    
    // Mute-Status zurücksetzen, falls Verbindung getrennt wurde
    isMuted = false;
    delay(10);
    return;
  }

  // Wenn frisch verbunden und nicht gemutet, LED sicher ausschalten
  if (!isMuted && digitalRead(ledPin) == HIGH) {
    digitalWrite(ledPin, LOW);
  }

  // 2. Knopf-Status mit Zeitstempel-Entprellung auslesen
  int reading = digitalRead(bootButton);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      // Nur auslösen, wenn der Knopf gedrückt wurde (HIGH -> LOW)
      if (buttonState == LOW) {
        isMuted = !isMuted;
        digitalWrite(ledPin, isMuted ? HIGH : LOW);

        // Tastenkombination Strg + Alt + M senden
        bleKeyboard.press(KEY_LEFT_CTRL);
        bleKeyboard.press(KEY_LEFT_ALT);
        bleKeyboard.press('m');
        delay(60); // Genug Zeit für GNOME/Wayland zum Erkennen
        bleKeyboard.releaseAll();
      }
    }
  }

  lastButtonState = reading;
  delay(5); // Entlastet die CPU und hält den Bluetooth-Stack stabil
}
