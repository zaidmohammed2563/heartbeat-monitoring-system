/*
 * heartbeat_monitor.ino
 * ---------------------
 * Real-time heartbeat monitor using a pulse sensor on Arduino UNO.
 *
 * Reads analog signal from pulse sensor on A0, computes BPM using
 * peak-detection algorithm, classifies heart rate zone, and alerts
 * via LEDs and buzzer on abnormal readings.
 *
 * Hardware:
 *   - Pulse Sensor → A0
 *   - LCD I2C (16x2) → A4 (SDA), A5 (SCL)
 *   - Green LED → Pin 7
 *   - Red LED   → Pin 8
 *   - Buzzer    → Pin 9
 *
 * Author: Mohammed Zaid
 * Date:   September 2023
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

// ── Pin Definitions ──────────────────────────────────────────────────────────
const int PULSE_PIN   = A0;
const int LED_GREEN   = 7;
const int LED_RED     = 8;
const int BUZZER_PIN  = 9;

// ── LCD (I2C address 0x27, 16 columns, 2 rows) ───────────────────────────────
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── State Variables ──────────────────────────────────────────────────────────
int   rawSignal      = 0;
int   bpm            = 0;
int   beatCount      = 0;
bool  pulseDetected  = false;
bool  lastPulseState = false;

unsigned long lastBeatTime    = 0;
unsigned long beatInterval    = 0;
unsigned long lastDisplayTime = 0;

// Rolling average buffer (5 samples) for stable BPM display
int bpmBuffer[BPM_BUFFER_SIZE];
int bpmIndex = 0;
bool bufferFull = false;

// ── Setup ────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(LED_GREEN,  OUTPUT);
  pinMode(LED_RED,    OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Heartbeat Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Initialising...");

  delay(1500);
  lcd.clear();

  Serial.println("timestamp_ms,bpm,zone");
}

// ── Main Loop ────────────────────────────────────────────────────────────────
void loop() {
  rawSignal = analogRead(PULSE_PIN);

  // Simple threshold-based peak detection
  // Threshold at ~512 (mid-range of 0-1023 ADC)
  pulseDetected = (rawSignal > PULSE_THRESHOLD);

  if (pulseDetected && !lastPulseState) {
    // Rising edge — new heartbeat detected
    unsigned long now = millis();
    beatInterval = now - lastBeatTime;
    lastBeatTime = now;

    if (beatInterval > MIN_BEAT_INTERVAL_MS && beatInterval < MAX_BEAT_INTERVAL_MS) {
      int instantBPM = 60000 / beatInterval;
      addToBuffer(instantBPM);
      bpm = getSmoothedBPM();
    }
  }
  lastPulseState = pulseDetected;

  // Update display and serial every 1 second
  if (millis() - lastDisplayTime >= DISPLAY_INTERVAL_MS) {
    lastDisplayTime = millis();
    String zone = getHeartRateZone(bpm);
    updateDisplay(bpm, zone);
    updateIndicators(zone);
    Serial.print(millis());
    Serial.print(",");
    Serial.print(bpm);
    Serial.print(",");
    Serial.println(zone);
  }
}

// ── Helper Functions ─────────────────────────────────────────────────────────

void addToBuffer(int value) {
  bpmBuffer[bpmIndex] = value;
  bpmIndex = (bpmIndex + 1) % BPM_BUFFER_SIZE;
  if (bpmIndex == 0) bufferFull = true;
}

int getSmoothedBPM() {
  int sum   = 0;
  int count = bufferFull ? BPM_BUFFER_SIZE : bpmIndex;
  if (count == 0) return 0;
  for (int i = 0; i < count; i++) sum += bpmBuffer[i];
  return sum / count;
}

String getHeartRateZone(int bpmVal) {
  if (bpmVal == 0)             return "READING...";
  if (bpmVal < BPM_LOW)        return "BRADYCARDIA";
  if (bpmVal <= BPM_NORMAL)    return "NORMAL";
  if (bpmVal <= BPM_ELEVATED)  return "ELEVATED";
  return "TACHYCARDIA";
}

void updateDisplay(int bpmVal, String zone) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BPM: ");
  lcd.print(bpmVal);

  lcd.setCursor(0, 1);
  // Truncate zone string to fit 16 chars
  if (zone.length() > 16) zone = zone.substring(0, 16);
  lcd.print(zone);
}

void updateIndicators(String zone) {
  if (zone == "NORMAL" || zone == "READING...") {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED,   LOW);
    noTone(BUZZER_PIN);
  } else if (zone == "ELEVATED") {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED,   HIGH);
    noTone(BUZZER_PIN);
  } else {
    // BRADYCARDIA or TACHYCARDIA
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED,   HIGH);
    tone(BUZZER_PIN, ALERT_FREQUENCY, ALERT_DURATION_MS);
  }
}
