# Project_13: Flame Sensor Voltage Monitor (Arduino Uno)

## Overview
This project implements a **flame sensor voltage monitoring system** using an **Arduino Uno**. The system reads the analog output from a flame sensor (IR receiver type), converts it to a voltage (0–5 V), displays the value on a **16×2 I2C LCD**, and indicates the voltage level via an **RGB LED**.

**Key behavior**: This flame sensor's output voltage **drops** when it detects a flame (IR radiation). Therefore:
- **Low voltage** (~0.2 V) = **Flame detected** (Red LED)
- **Medium voltage** (~2.6 V) = **No flame, ambient** (Green LED)
- **High voltage** (~4.9 V) = **No flame, bright ambient** (Blue LED)

---

## Hardware Components

| Component | Arduino Pin | Description |
|-----------|-------------|-------------|
| Flame Sensor (analog out) | A0 | IR flame sensor — outputs 0–5 V (drops when flame detected) |
| 16×2 LCD (I2C) | SDA (A4), SCL (A5) | I2C address 0x27 — shows voltage + threshold label |
| RGB LED (Common Anode) | R: D4, G: D3, B: D2 | Color indicates voltage range |
| Arduino Uno | — | Microcontroller board |

### Wiring Notes
- Flame sensor VCC → 5V, GND → GND, OUT → A0
- LCD I2C: VCC → 5V, GND → GND, SDA → A4, SCL → A5
- RGB LED: Each color through 220 Ω resistor to respective pin; common anode to 5V

---

## Voltage Thresholds & LED/LCD Mapping

| Voltage Range | Condition | RGB LED | LCD Line 2 |
|---------------|-----------|---------|------------|
| **V > 3.5 V** | Bright ambient, no flame | **Blue** | `V > 3.3V` |
| **1.5 V ≤ V ≤ 3.5 V** | Normal ambient, no flame | **Green** | `1.8V<=V<=3.3V` |
| **V < 1.5 V** | **Flame detected** | **Red** | `V < 1.8V` |

> **Note on label discrepancy**: The code uses thresholds 3.5 V and 1.5 V, but LCD labels show 3.3 V and 1.8 V. The photos confirm actual readings: 4.9 V → Blue, 2.6 V → Green, 0.2 V → Red.

---

## How It Works

### Initialization (`setup()`)
1. Initialize LCD (16×2, I2C addr 0x27), turn on backlight
2. Start Serial at 9600 baud for debug output
3. Configure D2, D3, D4 as outputs for RGB LED

### Main Loop (`loop()`) — Runs every 500 ms
1. **Read sensor** — `analogRead(A0)` returns 0–1023
2. **Convert to voltage** — `V = (raw * 5.0) / 1023.0`
3. **Print to Serial** — Raw value and voltage (2 decimals)
4. **Update LCD Line 1** — `"la tension = X.XX"`
5. **Evaluate thresholds** and set LED + LCD Line 2:
   - `V > 3.5` → Blue LED, `"V > 3.3V"`
   - `V >= 1.5` → Green LED, `"1.8V<=V<=3.3V"`
   - `V < 1.5` → Red LED, `"V < 1.8V"`
6. **Delay 500 ms** before next reading

---

## Project Files

| File / Folder | Description |
|---------------|-------------|
| `Arduino_Code_Flame_Sensor_Voltage_Monitor/flame_sensor_voltage_monitor.ino` | Arduino sketch (main code) |
| `setup_unpowered.png` | Photo — wiring overview, unpowered |
| `setup_powered_overview.png` | Photo — complete setup powered on |
| `lcd_high_voltage_blue_led.png` | Photo — LCD showing ~4.9 V, Blue LED (no flame) |
| `lcd_medium_voltage_green_led.png` | Photo — LCD showing ~2.6 V, Green LED (no flame) |
| `lcd_low_voltage_red_led.png` | Photo — LCD showing ~0.2 V, Red LED (**flame detected**) |
| `demo_video.mp4` | Video demonstration of system in action |

---

## Software & Libraries

| Library | Purpose |
|---------|---------|
| `LiquidCrystal_I2C` | I2C LCD control (install via Library Manager: "LiquidCrystal I2C" by Frank de Brabander) |
| `Wire.h` (built-in) | I2C communication |

**IDE**: Arduino IDE 1.8.x or 2.x

---

## Setup Instructions

1. **Install library**:
   - Arduino IDE → Sketch → Include Library → Manage Libraries
   - Search "LiquidCrystal I2C" → Install (by Frank de Brabander)

2. **Wire hardware** per table above and `setup_powered_overview.png`

3. **Upload sketch**:
   - Open `Arduino_Code_Flame_Sensor_Voltage_Monitor/flame_sensor_voltage_monitor.ino`
   - Select Board: **Arduino Uno**, correct Port
   - Click Upload

4. **Test**:
   - Open Serial Monitor (9600 baud) to see raw/voltage readings
   - Observe LCD: Line 1 = voltage, Line 2 = threshold label
   - Observe RGB LED color
   - Bring flame (lighter/candle) near sensor → voltage drops → Red LED + "V < 1.8V"

---

## Example Output

**Serial Monitor:**
```
variable input = 1002
la tension = 4.90
variable input = 532
la tension = 2.60
variable input = 41
la tension = 0.20
```

**LCD Display (three states):**
```
la tension = 4.90        | la tension = 2.60        | la tension = 0.20
V > 3.3V        (Blue)   | 1.8V<=V<=3.3V  (Green)   | V < 1.8V        (Red)
```

---

## Project Structure
```
Project_13/
├── Arduino_Code_Flame_Sensor_Voltage_Monitor/
│   └── flame_sensor_voltage_monitor.ino
├── setup_unpowered.png
├── setup_powered_overview.png
├── lcd_high_voltage_blue_led.png
├── lcd_medium_voltage_green_led.png
├── lcd_low_voltage_red_led.png
├── demo_video.mp4
└── README.md
```

---

## Author
**Hadji Rayane**