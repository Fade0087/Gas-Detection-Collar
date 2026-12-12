# 📦 Bill of Materials (BOM)

![Components](https://img.shields.io/badge/Total%20Line%20Items-15-informational?style=flat-square)
![Power](https://img.shields.io/badge/Supply-2S%20Li--Ion%20~8.08V-yellow?style=flat-square)
![Controller](https://img.shields.io/badge/MCU-Arduino%20Nano-00979D?style=flat-square)

| Sl. No.| Category         | Component                | Specification / Value      | Qty | Role in System                                         |
| :----: | :--------------: | :----------------------: | :------------------------: | :-: | :----------------------------------------------------: |
| 1      | **Controller**   | Arduino Nano             | ATmega328P (5V logic)      | 1   | Core state-machine controller                          |
| 2      | **Sensor**       | MQ-2 Gas Sensor Module   | Analog + Digital breakout  | 1   | Detects combustible gas / refrigerant leaks (`A0`)     |
| 3      | **Actuator**     | SG90 Micro Servo         | 4.8V–6.0V PWM              | 1   | Drives mechanical pipe-blocking baffle (`D6`)          |
| 4      | **Power**        | Li-ion Rechargeable Cell | 3.7V nominal (18650)       | 2   | Series battery pack (~8.08V charged)                   |
| 5      | **Power**        | Battery Holder           | 2-Slot Series 18650 Holder | 1   | Houses and connects the 2 Li-ion cells                 |
| 6      | **Power**        | Master Power Switch      | 12V Rocker / Toggle Switch | 1   | Main battery disconnect switch                         |
| 7      | **Regulation**   | Rectifier Diodes         | `1N4007` (1A, 1000V)       | 4   | Series voltage dropper (~2.8V drop → ~5.3V servo rail) |
| 8      | **Alert**        | Piezo Buzzer             | HYDZ Active Piezo Buzzer   | 1   | Continuous audible alarm on leak trip (`D8`)           |
| 9      | **UI / Control** | Tactile Push Button      | 2-pin / 4-pin Momentary    | 1   | Manual fail-safe latch reset (`D2`)                    |
| 10     | **Indicator**    | Red LED                  | 5mm Diffused               | 1   | Leak alert / latched fault indicator (`D9`)            |
| 11     | **Indicator**    | Green LED                | 5mm Diffused               | 1   | Normal / safe pipeline indicator (`D10`)               |
| 12     | **Passive**      | Carbon Film Resistors    | `220 Ω` (1/4W)             | 2   | Current-limiting resistors for Red and Green LEDs      |
| 13     | **Prototyping**  | Solderless Breadboard    | 840-Point Tie-Point Board  | 1   | Main circuit bus and component mounting                |
| 14     | **Wiring**       | Jumper Wires (M–M)       | Male-to-Male               | 11  | Breadboard rail and logic interconnects                |
| 15     | **Wiring**       | Jumper Wires (F–M)       | Female-to-Male             | 3   | Off-board MQ-2 sensor collar harness                   |
