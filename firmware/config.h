/*
 * config.h
 * --------
 * Configuration constants for heartbeat_monitor.ino
 * Adjust these to calibrate the system for your hardware.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ── Pulse Sensor ─────────────────────────────────────────────────────────────
// ADC threshold (0–1023) to detect a pulse peak.
// Increase if detecting false positives; decrease if missing beats.
#define PULSE_THRESHOLD       512

// Valid beat interval range (ms) to filter noise
// Corresponds to ~30 BPM (2000ms) to ~200 BPM (300ms)
#define MIN_BEAT_INTERVAL_MS  300
#define MAX_BEAT_INTERVAL_MS  2000

// ── BPM Smoothing ─────────────────────────────────────────────────────────────
// Number of samples in the rolling average buffer
#define BPM_BUFFER_SIZE       5

// ── Heart Rate Zone Thresholds (BPM) ─────────────────────────────────────────
#define BPM_LOW               60    // Below this → BRADYCARDIA
#define BPM_NORMAL            100   // 60–100 → NORMAL
#define BPM_ELEVATED          120   // 100–120 → ELEVATED; above → TACHYCARDIA

// ── Alert Settings ────────────────────────────────────────────────────────────
#define ALERT_FREQUENCY       1000  // Buzzer frequency in Hz
#define ALERT_DURATION_MS     200   // Buzzer beep duration in ms

// ── Display ───────────────────────────────────────────────────────────────────
#define DISPLAY_INTERVAL_MS   1000  // How often to refresh LCD & serial output

#endif // CONFIG_H
