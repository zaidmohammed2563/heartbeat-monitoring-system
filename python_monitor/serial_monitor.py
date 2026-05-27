"""
serial_monitor.py
-----------------
Reads BPM data from Arduino over serial and displays a live
rolling plot with zone color-coding.

Usage:
    python serial_monitor.py --port /dev/ttyUSB0 --baud 9600
    python serial_monitor.py --port COM3          --baud 9600   (Windows)

Requirements:
    pip install pyserial matplotlib
"""

import argparse
import csv
import threading
import time
from collections import deque
from datetime import datetime
from pathlib import Path

import serial
import matplotlib.pyplot as plt
import matplotlib.animation as animation

# ── Config ────────────────────────────────────────────────────────────────────
MAX_POINTS    = 60          # Show last 60 seconds on the plot
LOG_FILE      = f"bpm_log_{datetime.now().strftime('%Y%m%d_%H%M%S')}.csv"
ZONE_COLORS   = {
    "NORMAL":      "#2ECC71",
    "ELEVATED":    "#F39C12",
    "BRADYCARDIA": "#3498DB",
    "TACHYCARDIA": "#E74C3C",
    "READING...":  "#95A5A6",
}

# ── Shared State ─────────────────────────────────────────────────────────────
bpm_data     = deque(maxlen=MAX_POINTS)
time_data    = deque(maxlen=MAX_POINTS)
zone_data    = deque(maxlen=MAX_POINTS)
latest_bpm   = 0
latest_zone  = "READING..."
lock         = threading.Lock()
start_time   = time.time()


def serial_reader(port: str, baud: int, log_path: Path):
    """Background thread: reads serial lines, parses CSV, updates shared state."""
    global latest_bpm, latest_zone

    with open(log_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["timestamp", "bpm", "zone"])

        try:
            ser = serial.Serial(port, baud, timeout=2)
            print(f"Connected to {port} at {baud} baud")
        except serial.SerialException as e:
            print(f"Serial error: {e}")
            return

        # Skip the header line from Arduino
        ser.readline()

        while True:
            try:
                line = ser.readline().decode("utf-8", errors="ignore").strip()
                if not line:
                    continue

                parts = line.split(",")
                if len(parts) != 3:
                    continue

                _, bpm_str, zone = parts
                bpm = int(bpm_str)

                with lock:
                    elapsed = time.time() - start_time
                    bpm_data.append(bpm)
                    time_data.append(elapsed)
                    zone_data.append(zone)
                    latest_bpm  = bpm
                    latest_zone = zone

                writer.writerow([datetime.now().isoformat(), bpm, zone])
                f.flush()

            except (ValueError, serial.SerialException):
                continue


def setup_plot():
    fig, ax = plt.subplots(figsize=(12, 5))
    fig.patch.set_facecolor("#1A1A2E")
    ax.set_facecolor("#16213E")
    ax.set_title("Live Heartbeat Monitor", color="white", fontsize=14, pad=12)
    ax.set_xlabel("Time (s)", color="#A0A0B0")
    ax.set_ylabel("BPM", color="#A0A0B0")
    ax.tick_params(colors="#A0A0B0")
    ax.spines["bottom"].set_color("#A0A0B0")
    ax.spines["left"].set_color("#A0A0B0")
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)

    # Zone reference lines
    ax.axhline(y=60,  color="#3498DB", linestyle="--", alpha=0.4, linewidth=1, label="Bradycardia (<60)")
    ax.axhline(y=100, color="#F39C12", linestyle="--", alpha=0.4, linewidth=1, label="Elevated (>100)")
    ax.axhline(y=120, color="#E74C3C", linestyle="--", alpha=0.4, linewidth=1, label="Tachycardia (>120)")
    ax.set_ylim(30, 180)
    ax.legend(loc="upper right", facecolor="#1A1A2E", labelcolor="#A0A0B0", fontsize=8)

    line,    = ax.plot([], [], color="#2ECC71", linewidth=2)
    bpm_text = ax.text(0.02, 0.92, "", transform=ax.transAxes,
                       color="white", fontsize=16, fontweight="bold")
    zone_text = ax.text(0.02, 0.80, "", transform=ax.transAxes,
                        color="white", fontsize=11)

    def animate(_frame):
        with lock:
            xs = list(time_data)
            ys = list(bpm_data)
            bpm  = latest_bpm
            zone = latest_zone

        if not xs:
            return line, bpm_text, zone_text

        line.set_data(xs, ys)
        ax.set_xlim(max(0, xs[-1] - MAX_POINTS), xs[-1] + 2)
        color = ZONE_COLORS.get(zone, "#FFFFFF")
        line.set_color(color)
        bpm_text.set_text(f"BPM: {bpm}")
        bpm_text.set_color(color)
        zone_text.set_text(f"Zone: {zone}")
        zone_text.set_color(color)
        return line, bpm_text, zone_text

    ani = animation.FuncAnimation(fig, animate, interval=1000, blit=True)
    plt.tight_layout()
    plt.show()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--port",  required=True,  help="Serial port (e.g. COM3 or /dev/ttyUSB0)")
    parser.add_argument("--baud",  type=int, default=9600)
    args = parser.parse_args()

    log_path = Path(LOG_FILE)
    print(f"Logging to {log_path}")

    reader_thread = threading.Thread(
        target=serial_reader, args=(args.port, args.baud, log_path), daemon=True
    )
    reader_thread.start()
    setup_plot()


if __name__ == "__main__":
    main()
