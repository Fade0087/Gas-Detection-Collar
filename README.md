<div align="center">

# 🛡️ Smart AC Pipeline Leakage Detection & Zonal Blocking System

**Modular Embedded Hardware Prototype for Automated Gas Leak Containment**

![Platform](https://img.shields.io/badge/Platform-Arduino%20Nano-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Firmware-Embedded%20C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Sensor](https://img.shields.io/badge/Sensor-MQ--2%20Analog-orange?style=for-the-badge)
![Actuator](https://img.shields.io/badge/Actuator-SG90%20Servo-blue?style=for-the-badge)
![Status](https://img.shields.io/badge/Prototype-v1.0%20Tested-success?style=for-the-badge)

</div>

---

## 📸 Prototype Showcase

| Full System Architecture & Breadboard Layout | Servo-Actuated Pipe Blocking Gate |
| :---: | :---: |
| ![System Overview](media/system-overview.jpeg) | ![Valve Mechanism](media/valve-mechanism.jpeg) |
| *Top-down view showing the 2S Li-ion pack, main cutoff switch, Arduino Nano control board, and pipe test rig.* | *Close-up of the SG90 micro servo mounted to actuate the rigid pipe-sealing baffle.* |

---

## 📋 Overview

The **Smart AC Pipeline Leakage Detection & Zonal Blocking System** is a modular embedded prototype built around an **Arduino Nano** to detect and physically isolate gas or refrigerant leaks along air conditioning pipelines before they reach hazardous concentrations.

The system monitors pipeline segments using detachable sensor collars that hold **MQ-2 gas sensors** directly against the pipe wall for rapid detection and tool-free maintenance. Under normal operating conditions, a **Green LED** remains illuminated and the pipeline passage stays open.

### ⚡ Automated Containment Sequence
When gas concentration crosses the safety threshold (`A0`), the state machine executes a three-stage fail-safe response:

1. **🔒 Automated Path Blocking:** An **SG90 micro servo** rotates a rigid blocking sheet across the pipe passage to physically halt further gas flow.
2. **🚨 Local Audio-Visual Alarm:** The status indicator switches from Green to a **Red LED** while driving a continuous **piezo buzzer**.
3. **🛑 Fail-Safe Manual Latch:** Even if ambient gas disperses, the pipe remains sealed and the alarm stays latched until an operator physically inspects the site and presses the **manual reset push button (`D2`)**, silencing the buzzer, reopening the gate, and restoring the safe Green state.

> **Scalability:** The detachable 1-meter collar architecture lays the groundwork for multi-zone pinpoint leak localization across full-length residential and commercial HVAC pipelines.

---

## ⚙️ Hardware Architecture & Power Isolation

* **Microcontroller:** Arduino Nano (ATmega328P)
* **Gas Sensing:** MQ-2 analog gas/smoke sensor mounted on a modular pipe collar
* **Valve Actuation:** SG90 micro servo driving a mechanical pipe-blocking shutter
* **Dual-Rail Power Design:** Powered by a **2 × 3.7V Li-ion battery pack (~8.08V)** through a master rocker switch:
  * **Logic Rail (`VIN` → `5V`):** Feeds `VIN` on the Arduino Nano directly; the onboard 5V regulator powers the MQ-2 heater/sensor and status indicators.
  * **Isolated Servo Rail (`~5.3V`):** Steps down the `8.08V` pack through **four `1N4007` silicon diodes in series** ($\approx 2.8\text{V}$ total forward drop), isolating high-current servo startup transients from the MCU rail to prevent voltage sags and brownout resets.

---

## 📂 Repository Structure

    ├── docs/
    │   ├── bom.md          # Complete Bill of Materials
    │   └── wiring.md       # Pinout mapping and subsystem circuit guide
    ├── firmware/
    │   └── gas_leak_shutoff.ino
    ├── media/
    │   ├── system-overview.jpeg
    │   ├── valve-mechanism.jpeg
    │   └── side-profile.jpeg
    ├── .gitignore
    └── README.md

---

## 🚀 Quick Start

1. **Assemble Hardware:** Wire the breadboard and power rails following [`docs/wiring.md`](docs/wiring.md) and [`docs/bom.md`](docs/bom.md).
2. **Flash Firmware:** Open the `.ino` sketch in Arduino IDE, select **Board: Arduino Nano** (`ATmega328P`), and upload.
3. **Sensor Warm-Up:** Turn on the main power switch and allow **20–30 seconds** for the MQ-2 heating element to stabilize in clean air (`Green LED` ON, gate open).
4. **Test & Reset:** Introduce test gas near the sensor collar to verify servo closure and alarm latching, then press the tactile reset button (`D2`) to restore normal operation.

---

## 📄 Documentation

* 📦 **[Bill of Materials (`docs/bom.md`)](docs/bom.md)** — Full component list, quantities, and hardware notes.
* 🔌 **[Pinout & Wiring Guide (`docs/wiring.md`)](docs/wiring.md)** — Pin assignments, diode dropper chain, and rail connections.
