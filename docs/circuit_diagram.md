# Circuit Diagram & Wiring Guide

## Full Wiring Diagram (ASCII)

```
Arduino UNO
───────────────────────────────────────────────────
               ┌─────────────┐
               │  Arduino    │
               │  UNO R3     │
    5V  ───────┤ 5V          │
    GND ───────┤ GND         │
               │             ├──── A0 ◄── Pulse Sensor SIG
               │             ├──── A4 (SDA) ◄──► LCD SDA
               │             ├──── A5 (SCL) ◄──► LCD SCL
               │             ├──── D7 ──► 220Ω ──► [GREEN LED] ──► GND
               │             ├──── D8 ──► 220Ω ──► [RED LED]   ──► GND
               │             ├──── D9 ──► [BUZZER +]  ──► GND
               └─────────────┘

Pulse Sensor:
  VCC ──► 5V
  GND ──► GND
  SIG ──► A0

LCD I2C Module (already has I2C backpack):
  VCC ──► 5V
  GND ──► GND
  SDA ──► A4
  SCL ──► A5
```

## Component Notes

### Pulse Sensor (KY-039 / Pulse Sensor Amped)
- Place fingertip on the sensor window for best readings
- Keep ambient light constant — bright sunlight causes noise
- Allow 10 seconds for signal to stabilize on new placement

### LCD I2C Address
- Default address is `0x27`. If LCD doesn't display, try `0x3F`
- Use I2C scanner sketch to confirm: 
  ```cpp
  #include <Wire.h>
  void setup() { Wire.begin(); Serial.begin(9600); }
  void loop() {
    for (byte a = 1; a < 127; a++) {
      Wire.beginTransmission(a);
      if (Wire.endTransmission() == 0) {
        Serial.print("Found I2C device at 0x");
        Serial.println(a, HEX);
      }
    }
    delay(5000);
  }
  ```

### LED Resistors
- 220Ω resistors for both LEDs (5V operation)
- Formula: R = (Vcc - Vf) / If = (5 - 2) / 0.02 = 150Ω minimum; 220Ω is safe

### Buzzer
- Passive piezo buzzer (not active)
- Driven with `tone(pin, frequency, duration)`
- Active buzzers will work too — just use `digitalWrite` HIGH/LOW instead
