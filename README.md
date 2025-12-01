# ESP32 Automated pH Controller

This project implements a closed-loop Proportional controller to maintain a specific pH level in a bioreactor. It reads an analog pH sensor and automatically triggers Acid or Base peristaltic pumps to adjust the levels, featuring safety "mixing" delays to prevent overdosing.

## 🧪 Features

* **Dual Pump Control:** Automatically dispenses Acid (pH Down) or Base (pH Up) based on current readings.
* **Hysteresis (Deadband):** Prevents the pumps from flickering on/off when the pH is close to the target.
* **Safety Mixing Logic:** Implements a `MixWaitTime` (default 60s) after dosing to allow the solution to circulate before reading/dosing again.
* **Signal Smoothing:** Uses an array-based averaging algorithm to filter out sensor noise.
* **2-Point Calibration:** Software support for calibrating specific probe voltages at pH 4.0 and pH 7.0.

## 🛠️ Hardware Requirements

* **Microcontroller:** ESP32 Development Board.
* **Sensor:** Analog pH Probe + Interface Board (e.g., PH-4502C or Gravity Analog pH).
* **Actuators:** 2x Peristaltic Pumps (12V or 5V).
* **Driver:** 2-Channel Relay Module or MOSFETs to drive the pumps.
* **Power Supply:** Appropriate power for the pumps and ESP32.

## 🔌 Wiring

**Warning:** The code uses GPIO 6 and 7. On many ESP32 boards, these are connected to the internal SPI Flash memory. **You likely need to change these to safe output pins (e.g., GPIO 26, 27, 14, or 12).**

| Component | Pin Name | Code Definition | Recommended ESP32 Pin |
| :--- | :--- | :--- | :--- |
| **pH Sensor** | Analog Out | `SensorPin` | GPIO 36 (VP) or 34 |
| **Acid Pump** | Control Pin | `AcidPumpPin` | GPIO 26 |
| **Base Pump** | Control Pin | `BasePumpPin` | GPIO 27 |



## ⚙️ Configuration

Open the main `.ino` file to adjust the system settings at the top:

```cpp
#define TargetPH 10.0         // The pH level you want to maintain
#define Deadband 0.1          // Allowed fluctuation (e.g., 9.9 - 10.1 is acceptable)
#define DoseTime 500          // How long the pump runs per dose (in milliseconds)
#define MixWaitTime 60000     // How long to wait after dosing before checking again
