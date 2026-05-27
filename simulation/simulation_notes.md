# Tinkercad Simulation Notes

## How to Run the Virtual Simulation

1. Go to [tinkercad.com](https://www.tinkercad.com) and sign in (free account).
2. Navigate to **Circuits → Create new Circuit**.
3. Click the **Import** button and upload `tinkercad_export.json`.
4. Click **Start Simulation**.

## Simulating Pulse Input
Since Tinkercad doesn't natively simulate a pulse sensor, we use a **potentiometer** on A0:
- Slowly turn the potentiometer knob above and below the threshold (512 / 1023 × 5V ≈ 2.5V)
- This mimics the rising/falling edges of a real heartbeat signal
- Each threshold crossing triggers a beat detection event

## Simulated Component Mapping

| Real Component | Tinkercad Substitute |
|----------------|---------------------|
| Pulse Sensor KY-039 | Potentiometer on A0 |
| LCD I2C | LCD with I2C Backpack |
| Buzzer | Piezo Buzzer (standard) |
| Green/Red LEDs | Standard 5mm LEDs |

## Serial Monitor in Tinkercad
- Click **Code → Blocks/Text** and switch to **Serial Monitor** tab during simulation
- BPM values and zones will print every second in the format: `timestamp_ms,bpm,zone`

## Screenshot
(Screenshots from Tinkercad simulation session were taken during development — see `/docs/` for wiring diagram reference.)
