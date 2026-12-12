# 🔌 Pinout & Wiring Guide

![Logic Level](https://img.shields.io/badge/Logic%20Voltage-5V-blue?style=flat-square)
![Servo Rail](https://img.shields.io/badge/Servo%20Rail-~5.3V%20Diode--Isolated-success?style=flat-square)

---

## 1. Arduino Nano Pinout Map

| Arduino Pin | Mode / Type      | Connected Component            | Circuit Detail & Function                                 |
| :---------: | :--------------: | :----------------------------: | :-------------------------------------------------------: |
| **`A0`**    | `INPUT` (Analog) | MQ-2 Gas Sensor (`AO`)         | Reads continuous analog gas concentration                 |
| **`D2`**    | `INPUT_PULLUP`   | Tactile Push Button (`L1`)     | Active-LOW manual reset trigger (other leg to `GND`)      |
| **`D6`**    | `OUTPUT` (PWM)   | SG90 Servo (`Signal` / Orange) | PWM control signal for pipe gate open/close angles        |
| **`D8`**    | `OUTPUT`         | HYDZ Piezo Buzzer (`+`)        | Drives audible alarm during latched leak state            |
| **`D9`**    | `OUTPUT`         | Red LED (`Anode`)              | Connects via `220 Ω` resistor; indicates leak latched     |
| **`D10`**   | `OUTPUT`         | Green LED (`Anode`)            | Connects via `220 Ω` resistor; indicates normal state     |
| **`VIN`**   | Power Input      | Battery Pack (`+8.08V`)        | Unregulated input from master switch to onboard regulator |
| **`5V`**    | Power Output     | Breadboard `+` Rail            | Regulated 5V output powering the MQ-2 sensor              |
| **`GND`**   | Ground           | Breadboard `-` Rail            | Common reference ground across all subsystems             |

---

## 2. Subsystem Circuit Connections

### 🔋 Power Distribution & Diode Dropper Stage
To prevent high-current servo spikes from resetting the Arduino Nano, the `8.08V` battery pack splits into two paths after the main power switch:

1. **Primary Battery Feed:**
   * **Battery `+8.08V` (Switched)** → Arduino Nano **`VIN`** AND **Breadboard Row 1** (Diode 1 Anode).
   * **Battery `-VE` (GND)** → **Breadboard `-` (GND) Rail**.
2. **4× `1N4007` Series Voltage Dropper (`8.08V` → `~5.3V`):**
   * **Diode 1:** Anode (`+`) at Breadboard Row 1 → Cathode (`-`, silver band) to Diode 2 Anode.
   * **Diode 2:** Anode (`+`) from Diode 1 → Cathode (`-`) to Diode 3 Anode.
   * **Diode 3:** Anode (`+`) from Diode 2 → Cathode (`-`) to Diode 4 Anode.
   * **Diode 4:** Anode (`+`) from Diode 3 → Cathode (`-`) outputs **~5.3V** for the SG90 servo.
3. **Logic Power Rail:**
   * **Arduino `5V`** → **Breadboard `+` Rail**
   * **Arduino `GND`** → **Breadboard `-` (GND) Rail**

---

### 🌫️ MQ-2 Gas Sensor (Detachable Collar)
| MQ-2 Pin  | Destination           | Wire Type      |
| :-------: | :-------------------: | :------------: |
| **`VCC`** | Breadboard `+5V` Rail | Female-to-Male |
| **`GND`** | Breadboard `GND` Rail | Female-to-Male |
| **`AO`**  | Arduino Nano **`A0`** | Female-to-Male |

---

### 🦾 SG90 Micro Servo (Valve Gate Actuator)
| Servo Wire            | Destination                          | Notes                             |
| :-------------------: | :----------------------------------: | :-------------------------------: |
| **`VCC` (Red)**       | **4th `1N4007` Diode Cathode (`-`)** | Dedicated ~5.3V isolated supply   |
| **`GND` (Brown)**     | Breadboard `GND` Rail                | Shares common ground with Arduino |
| **`Signal` (Orange)** | Arduino Nano **`D6`**                | 50 Hz PWM control line            |

---

### 🚨 LEDs, Buzzer & Reset Switch
* **Green LED (Safe):** Anode (`+`) → `220 Ω` resistor → **`D10`** | Cathode (`-`) → `GND` Rail
* **Red LED (Alert):** Anode (`+`) → `220 Ω` resistor → **`D9`** | Cathode (`-`) → `GND` Rail
* **HYDZ Piezo Buzzer:** Positive (`+`) → **`D8`** | Negative (`-`) → `GND` Rail
* **Manual Reset Button:** Terminal `L1` → **`D2`** | Terminal `L2` → `GND` Rail

---

## 3. Side-Profile Hardware Reference

![Side Profile Layout](media/side-profile.jpeg)
*Side-elevation view of the breadboard wiring, indicator LEDs, piezo buzzer, and pipe test assembly.*
