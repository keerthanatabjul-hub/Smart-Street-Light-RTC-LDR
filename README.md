# 💡 EcoLight Maestro
### RTC-Based Adaptive Smart Street Lighting System with IoT Monitoring

**Smart lighting • Adaptive control • Live IoT telemetry**

![ARM7](https://img.shields.io/badge/ARM7-LPC2129-2563EB?style=for-the-badge)
![Embedded C](https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
![ESP32](https://img.shields.io/badge/ESP32-WiFi-E7352C?style=for-the-badge&logo=espressif)
![MQTT](https://img.shields.io/badge/MQTT-HiveMQ-660066?style=for-the-badge)
![Proteus](https://img.shields.io/badge/Simulation-Proteus-16A34A?style=for-the-badge)
![Keil](https://img.shields.io/badge/IDE-Keil%20uVision-F59E0B?style=for-the-badge)

**4 lighting zones · 3 configurable thresholds · 4 brightness levels**

[Features](#-implemented-features) • [Architecture](#-system-architecture) • [Working Principle](#️-working-principle) • [Configuration](#-local-configuration-and-status-interface) • [Calibration](#-user-configurable-ldr-threshold-calibration) • [MQTT](#-esp32-and-mqtt-integration) • [Project Structure](#-project-structure) • [How to Run](#️-how-to-run) • [Demonstrations](#-project-demonstrations) • [Screenshots](#-screenshots)

---

## 📖 Project Overview

EcoLight Maestro is an embedded street lighting prototype designed to reduce unnecessary lighting by combining RTC-based scheduling, ambient light measurement, adaptive brightness and zone-wise motion monitoring. A password-protected LCD and keypad interface enables local configuration. The LPC2129 firmware is demonstrated through Proteus simulation, while a physical ESP32 gateway receives UART telemetry and publishes it to HiveMQ MQTT for live monitoring through mobile and laptop dashboards.

## ✨ Implemented Features

| Feature | Description |
|---|---|
| RTC scheduling | Configurable ON and OFF times, date and time management |
| Automatic mode | Lighting decisions based on schedule and ambient light |
| Manual mode | Local manual lighting operation |
| Adaptive brightness | 0%, 30%, 60% and 100% brightness levels |
| Threshold editing | Configurable ADC thresholds T100, T60 and T30 |
| Four-zone lighting | Individual brightness status for Z1–Z4 |
| Motion detection | Zone-wise motion input monitoring for Z1–Z4 |
| Password protection | Password-based access to configuration menus |
| Change password | Local password modification through keypad |
| Status display (STS) | View operating status, faults, motion and lighting schedule |
| Fault monitoring | Fault status and alarm indication |
| Menu exit | Option 8 exits the applicable configuration menu |
| IoT monitoring | UART-to-MQTT telemetry via ESP32 and HiveMQ |
| Circular buffer event logging | Stores the 10 most recent system events with automatic overwrite of the oldest record |
| Automatic menu timeout | Exits the configuration interface and resumes normal lighting operation |

## 🏗️ System Architecture

```mermaid
flowchart TD
    LDR[LDR sensor] --> MCU[LPC2129 ARM7]
    RTC[RTC scheduling] --> MCU
    MOT[Zone motion inputs] --> MCU
    KEY[Keypad and external interrupt] --> MCU
    MCU --> LCD[LCD status and configuration]
    MCU --> LED[Four-zone LED brightness control]
    MCU --> ALARM[Fault and alarm indication]
    MCU --> UART[UART 9600 baud]
    UART --> COM[Proteus COMPIM and PC COM port]
    COM --> ESP[Physical ESP32 gateway]
    ESP -->|Wi-Fi and MQTT| BROKER[HiveMQ broker]
    BROKER --> MOBILE[Mobile MQTT client]
    BROKER --> PC[Laptop MQTT client]
    classDef input fill:#DBEAFE,stroke:#2563EB,color:#172554
    classDef core fill:#D1FAE5,stroke:#059669,color:#064E3B
    classDef output fill:#FEF3C7,stroke:#D97706,color:#78350F
    classDef network fill:#EDE9FE,stroke:#7C3AED,color:#3B0764
    class LDR,RTC,MOT,KEY input
    class MCU,ESP core
    class LCD,LED,ALARM output
    class UART,COM,BROKER,MOBILE,PC network
```

## ⚙️ Working Principle

1. Read ambient light through the LDR and ADC.
2. Read RTC date and time and evaluate the configured lighting schedule.
3. Determine brightness according to operating mode, thresholds and motion inputs.
4. Update the four lighting zones and LCD status.
5. Monitor fault and alarm conditions.
6. Allow authorized users to edit configuration through the keypad.
7. Transmit status lines through UART to the ESP32 gateway for MQTT publishing.

### Firmware flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Initialize peripherals]
    B --> C[Read RTC, ADC and motion inputs]
    C --> D{Operating mode}
    D -->|AUTO| E[Evaluate schedule and thresholds]
    D -->|MANUAL| F[Apply manual settings]
    E --> G[Update zone brightness]
    F --> G
    G --> H[Monitor faults and alarm]
    H --> I[Update LCD and UART telemetry]
    I --> C
    classDef green fill:#D1FAE5,stroke:#059669,color:#064E3B
    classDef blue fill:#DBEAFE,stroke:#2563EB,color:#172554
    classDef amber fill:#FEF3C7,stroke:#D97706,color:#78350F
    class A,B green
    class C,E,F,G,I blue
    class D,H amber
```

## 🔐 Local Configuration and Status Interface

| Function | Purpose |
|---|---|
| Password entry | Restrict access to settings |
| Password change | Update local access password |
| RTC editing | Set hour, minute, second, day, date, month and year |
| ON time | Configure street light activation time |
| OFF time | Configure street light deactivation time |
| Threshold setting | Edit ADC brightness thresholds |
| STS display | Inspect brightness, motion, faults and schedule |
| Exit (8) | Leave the applicable menu |

### 📊 System Status Monitoring

The STS operation provides real-time system status through the keypad-based LCD interface.

The following parameters can be monitored:

- **Zone Brightness Monitoring:** Displays the individual brightness levels of all four zones (Z1, Z2, Z3 and Z4).
- **Lighting Schedule Monitoring:** Displays the configured ON and OFF times.
- **Fault Status Monitoring:** Displays the current system fault condition.
- **Motion Status Monitoring:** Displays whether motion is detected or not.

This feature provides local system diagnostics without requiring an external MQTT dashboard.

### ⏳ Automatic Menu Timeout and System Resumption

- Automatically exits the configuration interface when the permitted time limit expires.
- Displays "TIME LIMIT OVER" and "RESUMING..." on the LCD.
- Returns the system to normal street lighting operation.
- Prevents the system from remaining indefinitely in the configuration interface.

## 🎚️ User-Configurable LDR Threshold Calibration

The LPC2129 reads the LDR using its 10-bit ADC (0–1023). Three independently editable thresholds determine four base brightness levels during the active lighting schedule in AUTO mode.

| Threshold | Demonstrated setting | Input range |
|---|---:|---|
| T100 | 300 | 0–1023 |
| T60 | 600 | 0–1023 |
| T30 | 850 | 0–1023 |

| ADC region (illustrative) | Base brightness |
|---|---:|
| Below T100 | 100% |
| Between T100 and T60 | 60% |
| Between T60 and T30 | 30% |
| Above T30 | 0% |

Exact equality handling at threshold boundaries depends on the firmware comparisons. Motion and fault logic may affect the final zone outputs. The intended calibration order is T100 < T60 < T30; enforcement of this order has not been verified in source code.

### Brightness calibration figure

```mermaid
flowchart LR
    A[10-bit ADC] --> B{Threshold region}
    B -->|Below T100| C[100%]
    B -->|T100 to T60| D[60%]
    B -->|T60 to T30| E[30%]
    B -->|Above T30| F[0%]
    classDef bright fill:#FDE047,stroke:#A16207,color:#422006
    classDef medium fill:#FCD34D,stroke:#B45309,color:#422006
    classDef low fill:#FEF3C7,stroke:#D97706,color:#422006
    classDef off fill:#CBD5E1,stroke:#475569,color:#0F172A
    class C bright
    class D medium
    class E low
    class F off
```

### Calibration workflow

1. Enter the password-protected configuration menu using the keypad.
2. Select threshold calibration and view the existing values (`OLD T100:300`, `T60:600 T30:850`).
3. Enter T100, T60 and T30 individually using the LCD prompts and matrix keypad.
4. Observe `CAL UPDATED` after the calibration operation.
5. Return to normal operation and monitor ADC readings and brightness through STS, UART and MQTT.

This allows calibration without rebuilding the firmware. The Proteus I2C debugger shows EEPROM-bus transactions; persistence after a power cycle has not been independently verified.

### Demonstrated simulation results

| Test | Observed result |
|---|---|
| ADC = 341 | Display brightness 60% |
| ADC = 682 | Display brightness 30% |
| Threshold configuration | LCD displays `CAL UPDATED` |
| ON-time configuration | LCD displays `ON TIME SAVED` |
| Active schedule | ON 18:00, OFF 06:00, AUTO mode |
| Motion status | Z1=0, Z2=0, Z3=0, Z4=0 |
| Fault and alarm status | NO FAULT, IDLE |

The 682 ADC test is shown in the Proteus virtual terminal at simulated time 18:02:40 on 16/05/2026. These are prototype simulation observations, not measured field performance.

## 🧠 LPC2129 Peripherals and Interfaces

| Peripheral / interface | Application |
|---|---|
| GPIO | LED, keypad, LCD and digital input interfacing |
| ADC | LDR ambient light measurement |
| RTC | Date, time and lighting schedule |
| PWM / timers | Brightness control and timing |
| External interrupt (EINT0) | Menu activation and user interaction |
| UART | Serial telemetry to the ESP32 gateway |
| SPI / serial shift register | LED output expansion |
| I2C / EEPROM | Configuration storage interface |

## 📡 ESP32 and MQTT Integration

The ESP32 receives newline-delimited UART data at 9600 baud, trims whitespace, ignores empty messages and publishes each valid line to HiveMQ. The MQTT client checks connectivity and retries MQTT connections when disconnected.

| Parameter | Configuration |
|---|---|
| Wi-Fi mode | Station (WIFI_STA) |
| MQTT library | PubSubClient |
| Broker | broker.hivemq.com |
| TCP port | 1883 (unencrypted demonstration) |
| Topic | esp32/a7a9f4/streetlight |
| Publish QoS | 0 |
| Client ID | MAC-derived identifier |
| MQTT packet buffer | 1024 bytes |

**Security note:** This project uses the public HiveMQ broker over TCP port 1883 for demonstration purposes. This connection is unencrypted and is not intended for production deployment. TLS encryption and authenticated MQTT are listed as future enhancements.

### MQTT publish–subscribe flow

```mermaid
sequenceDiagram
    participant L as LPC2129
    participant E as ESP32
    participant H as HiveMQ
    participant M as Mobile
    participant P as Laptop
    M->>H: Subscribe to topic
    P->>H: Subscribe to topic
    L->>E: UART status line
    E->>H: MQTT PUBLISH
    H-->>M: Forward telemetry
    H-->>P: Forward telemetry
```

### Example telemetry

```text
========== ECOLIGHT STATUS ==========
TIME: 18:00:30
DATE: 16/05/2026
MODE: AUTO
ON TIME: 18:00
OFF TIME: 06:00
ADC: 341
THRESHOLDS: T100=300 T60=600 T30=850
DISPLAY B: 60%
ZONE BRIGHTNESS: Z1=60% Z2=60% Z3=60% Z4=60%
MOTION: Z1=0 Z2=0 Z3=0 Z4=0
FAULT: NO FAULT
ALARM: IDLE
```

The values above are example telemetry, not fixed operating settings. Mobile and laptop clients subscribe to the same topic using distinct client IDs. The custom HTML dashboard provides live IoT monitoring through MQTT over secure WebSockets and supports desktop and mobile browsers.

## 🛠️ Tools and Technologies

| Tool / technology | Purpose |
|---|---|
| Keil µVision | LPC2129 firmware development |
| Embedded C | ARM7 application and peripheral programming |
| Proteus | Circuit simulation and serial integration |
| COMPIM | Simulation-to-COM-port serial bridge |
| Virtual Terminal | Serial debugging in Proteus |
| I2C Debugger | Inspect I2C bus transactions in Proteus |
| Flash Magic | Physical LPC2129 programming tool |
| Arduino IDE / C++ | ESP32 gateway development |
| WiFi.h / PubSubClient.h | Network and MQTT communication |
| HiveMQ | MQTT broker and remote monitoring |
| Git / GitHub | Version control and project hosting |

## 📂 Project Structure

The repository uses a flat root layout for LPC2129 firmware source files, alongside separate directories for the ESP32 MQTT gateway, Proteus simulation and web-based dashboard. The inventory below reflects the documented repository structure.

```text
Smart-Street-Light-RTC-LDR/
├── README.md
├── .gitignore
├── smart_streetlight_mqtt/
│   └── smart_streetlight_mqtt.ino
├── proteus_simulation/
│   ├── mini_project.pdsprj
│   └── Street_Light.hex
├── mqtt_dashboard/
│   └── ecolight.html
├── Smart_Street_Light.lnp
├── Smart_Street_Light.sct
├── Smart_Street_Light.uvproj
├── Smart_Street_Light_Target 1.dep
├── Startup.s
├── Street_Light.lnp
├── Street_Light.sct
├── adc.c / adc.h
├── alarm.c / alarm.h
├── app.c / app.h
├── brightness.c / brightness.h
├── config.c / config.h
├── config_storage.c / config_storage.h
├── date_utils.c / date_utils.h
├── delay.c / delay.h
├── eeprom.c / eeprom.h
├── eint.c / eint.h
├── event_logger.c / event_logger.h
├── fault.c / fault.h
├── i2c.c / i2c.h
├── kpm.c / kpm.h
├── lcd.c / lcd.h
├── led.c / led.h
├── main.c
├── motion.c / motion.h
├── pin_connect_block.c / pin_connect_block.h
├── pwm.c / pwm.h
├── rtc.c / rtc.h
├── scheduler.c / scheduler.h
├── soft_uart.c / soft_uart.h
├── spi_shift.c / spi_shift.h
├── streetlight.c / streetlight.h
├── timer.c / timer.h
├── uart_monitor.c / uart_monitor.h
├── ui_mannager.c / ui_mannager.h
├── zone_light_spi.c / zone_light_spi.h
├── adc_defines.h
├── defines.h
├── kpm_defines.h
├── lcd_defines.h
├── i2c_defines.h
├── pin_fun_defines.h
├── types.h
├── britness.h
└── Generated Keil files (.crf, .d)
```

### Firmware File Information

Click a filename to open its source in this repository. Module descriptions are based on filenames and the documented architecture; individual implementations have not been inspected.

| Source file | Header file | Purpose |
|---|---|---|
| [main.c](main.c) | — | Program entry point |
| [app.c](app.c) | [app.h](app.h) | Application coordination |
| [streetlight.c](streetlight.c) | [streetlight.h](streetlight.h) | Street lighting control |
| [brightness.c](brightness.c) | [brightness.h](brightness.h) | Brightness decision logic |
| [scheduler.c](scheduler.c) | [scheduler.h](scheduler.h) | Lighting schedule logic |
| [motion.c](motion.c) | [motion.h](motion.h) | Motion input handling |
| [fault.c](fault.c) | [fault.h](fault.h) | Fault handling |
| [alarm.c](alarm.c) | [alarm.h](alarm.h) | Alarm handling |
| [config.c](config.c) | [config.h](config.h) | User configuration |
| [config_storage.c](config_storage.c) | [config_storage.h](config_storage.h) | Configuration storage |
| [event_logger.c](event_logger.c) | [event_logger.h](event_logger.h) | Event logging |
| [date_utils.c](date_utils.c) | [date_utils.h](date_utils.h) | Date utilities |
| [adc.c](adc.c) | [adc.h](adc.h) | ADC interface |
| [delay.c](delay.c) | [delay.h](delay.h) | Delay utilities |
| [eint.c](eint.c) | [eint.h](eint.h) | External interrupt interface |
| [i2c.c](i2c.c) | [i2c.h](i2c.h) | I2C communication |
| [eeprom.c](eeprom.c) | [eeprom.h](eeprom.h) | EEPROM interface |
| [kpm.c](kpm.c) | [kpm.h](kpm.h) | Matrix keypad interface |
| [lcd.c](lcd.c) | [lcd.h](lcd.h) | LCD interface |
| [led.c](led.c) | [led.h](led.h) | LED interface |
| [pin_connect_block.c](pin_connect_block.c) | [pin_connect_block.h](pin_connect_block.h) | Pin function configuration |
| [pwm.c](pwm.c) | [pwm.h](pwm.h) | PWM interface |
| [rtc.c](rtc.c) | [rtc.h](rtc.h) | Real-time clock interface |
| [timer.c](timer.c) | [timer.h](timer.h) | Timer interface |
| [soft_uart.c](soft_uart.c) | [soft_uart.h](soft_uart.h) | Software UART interface |
| [uart_monitor.c](uart_monitor.c) | [uart_monitor.h](uart_monitor.h) | UART status monitoring |
| [spi_shift.c](spi_shift.c) | [spi_shift.h](spi_shift.h) | SPI shift-register interface |
| [zone_light_spi.c](zone_light_spi.c) | [zone_light_spi.h](zone_light_spi.h) | SPI zone lighting interface |
| [ui_mannager.c](ui_mannager.c) | [ui_mannager.h](ui_mannager.h) | User interface management |

### 📡 ESP32 MQTT Gateway Firmware

The ESP32 acts as an IoT gateway between the LPC2129 microcontroller and the HiveMQ MQTT broker.

- UART-based telemetry reception
- Wi-Fi connectivity
- MQTT data publishing
- Desktop and mobile remote monitoring

**Source Code:**

[ESP32 MQTT Gateway Firmware](smart_streetlight_mqtt/smart_streetlight_mqtt.ino)

### Supporting headers

| File | Purpose |
|---|---|
| [adc_defines.h](adc_defines.h) | ADC definitions |
| [defines.h](defines.h) | Shared definitions |
| [kpm_defines.h](kpm_defines.h) | Keypad definitions |
| [lcd_defines.h](lcd_defines.h) | LCD definitions |
| [i2c_defines.h](i2c_defines.h) | I2C definitions |
| [pin_fun_defines.h](pin_fun_defines.h) | Pin function definitions |
| [types.h](types.h) | Shared data types |
| [britness.h](britness.h) | Brightness-related header (filename as shown) |

### Keil project and generated files

| File / extension | Purpose |
|---|---|
| `.gitignore` | Git exclusion rules |
| `Smart_Street_Light.uvproj` | Keil project configuration |
| `Startup.s` | ARM startup assembly |
| `Smart_Street_Light.sct`, `Street_Light.sct` | Linker scatter configuration |
| `Smart_Street_Light.lnp`, `Street_Light.lnp` | Linker input files |
| `Smart_Street_Light_Target 1.dep` | Build dependency information |
| `*.crf` | Compiler cross-reference output |
| `*.d` (including `faulty.d` and `startup.d`) | Generated dependency files |

Generated compiler and dependency files are included as build artifacts; they are not required to understand the main firmware architecture.

The repository includes the ESP32 MQTT gateway firmware, Proteus simulation project, compiled HEX file and web-based MQTT dashboard.

## ▶️ How to Run

1. Download or clone this repository.
2. Open `proteus_simulation/mini_project.pdsprj` in Proteus.
3. Select `Street_Light.hex` as the microcontroller Program File.
4. Connect the ESP32 to the laptop through USB.
5. Configure COMPIM with the ESP32 COM port and 9600 baud, 8N1 settings.
6. Upload the ESP32 MQTT gateway sketch with your own Wi-Fi credentials if not already programmed.
7. Close Arduino Serial Monitor.
8. Start the Proteus simulation.
9. Open the [Live IoT Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC-LDR/mqtt_dashboard/ecolight.html).
10. Observe real-time ADC, brightness, motion, RTC and fault status.

**Implementation note:** The LPC2129 controller and street-light circuit are demonstrated in Proteus simulation. The ESP32 is a physical gateway connected through the PC COM port using COMPIM. The gateway forwards the simulation telemetry to HiveMQ for remote dashboard monitoring. This is a prototype demonstration, not a field-installed street-light system.

## 🔄 Circular Buffer Based Event Logging

The EcoLight Maestro firmware includes a circular buffer mechanism for event logging, accessible through Operation 6 of the local configuration menu.

### Circular Buffer Concept

A circular buffer is a fixed-size data structure in which the index wraps back to the beginning after reaching the last available position.

It enables efficient memory utilization in embedded systems without requiring continuous dynamic memory allocation.

### Advantages

- Fixed memory utilization.
- Efficient event storage and retrieval.
- Suitable for resource-constrained microcontrollers.
- Useful for system monitoring and firmware debugging.

### Circular Buffer Architecture

```mermaid
flowchart LR
    A[System Events] --> B[Event Logger]
    B --> C[Circular Buffer]
    C --> D[Operation 6]
    D --> E[Event Access]
```

### Related Firmware Files

| File | Purpose |
|---|---|
| [event_logger.c](event_logger.c) | Event logging implementation |
| [event_logger.h](event_logger.h) | Event logging declarations |
| [ui_mannager.c](ui_mannager.c) | User menu interface |

## 🎥 Project Demonstrations

### 1. Short Project Demonstration

Watch a quick overview of EcoLight Maestro, highlighting its main features and system operation.

[▶️ Watch Short Project Demonstration](https://github.com/user-attachments/assets/dc815a2c-ce4e-4d2b-80aa-f868e73bf7fb)

### 2. Complete Project Demonstration

Watch the complete 18-minute EcoLight Maestro walkthrough, covering the firmware, Proteus simulation, RTC scheduling, adaptive brightness, threshold calibration, ESP32 MQTT integration and live IoT dashboard.

[▶️ Watch Complete Project Demonstration on YouTube](https://youtu.be/20IpW8f-O2k)

## 📸 Screenshots

Expand a category to view screenshots. Click a linked name or image to open the full-size image.

<details>
<summary><b>📁 Real-Time LCD Display</b></summary>
<br>

<table>
<tr>
<th>Screenshot</th>
<th>Preview</th>
</tr>
<tr>
<td><a href="https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f">Normal Operating Mode – RTC and Brightness Display</a></td>
<td><a href="https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f"><img width="1920" height="1080" alt="Normal Operating Mode – RTC and Brightness Display" src="https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f" /></a></td>
</tr>
</table>
</details>

### 🌐 Live IoT Dashboard

[🚀 Launch EcoLight Maestro Live Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC-LDR/mqtt_dashboard/ecolight.html)

The dashboard provides real-time monitoring of:

- LDR ADC values and ADC history
- Zone-wise street light brightness
- Motion detection
- AUTO/MANUAL operating mode
- RTC-based scheduling
- Fault detection and alarm status

**Dashboard Source:** [ecolight.html](mqtt_dashboard/ecolight.html)

> Note: Live telemetry is available when the Proteus simulation and ESP32 MQTT gateway are running.

<details>
<summary><b>📁 Desktop MQTT Dashboard</b></summary>
<br>

<table>
<tr><th>Screenshot</th><th>Preview</th></tr>
<tr><td>ADC History</td><td><img width="1920" height="1080" alt="ADC History" src="https://github.com/user-attachments/assets/a10d960f-0eda-4956-b947-1c2d21d055e9" /></td></tr>
<tr><td>Street Light Zones</td><td><img width="1920" height="1080" alt="Street Light Zones" src="https://github.com/user-attachments/assets/b5dac66a-4d4a-4710-b2e7-738390e8ad52" /></td></tr>
<tr><td>Live System Status</td><td><img width="1920" height="1080" alt="Live System Status" src="https://github.com/user-attachments/assets/add6213d-d0d0-4940-b395-608a62545e57" /><img width="1920" height="1080" alt="Additional Live System Status" src="https://github.com/user-attachments/assets/b80ec047-4dcb-4a6e-8456-513834057a4e" /></td></tr>
</table>
</details>

<details>
<summary><b>📁 Mobile MQTT Monitoring</b></summary>
<br>

<table>
<tr>
<th>Screenshot</th>
<th>Preview</th>
</tr>
<tr>
<td><a href="https://github.com/user-attachments/assets/61332b94-6881-4190-a255-e95f2034e0c3">Mobile MQTT Live Data</a></td>
<td><a href="https://github.com/user-attachments/assets/61332b94-6881-4190-a255-e95f2034e0c3"><img src="https://github.com/user-attachments/assets/61332b94-6881-4190-a255-e95f2034e0c3" width="150" alt="Mobile MQTT Live Data"></a></td>
</tr>
</table>
</details>

<details>
<summary><b>📁 Threshold Configuration</b></summary>
<br>

<table>
<tr><th>Screenshot</th><th>Preview</th></tr>
<tr><td><a href="https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750">Existing threshold values</a></td><td><a href="https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750"><img width="1920" height="1080" alt="Existing threshold values" src="https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e">T100 editing</a></td><td><a href="https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e"><img width="1920" height="1080" alt="T100 editing" src="https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be">T60 editing</a></td><td><a href="https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be"><img width="1920" height="1080" alt="T60 editing" src="https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091">T30 editing</a></td><td><a href="https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091"><img width="1920" height="1080" alt="T30 editing" src="https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79">Calibration confirmation</a></td><td><a href="https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79"><img width="1920" height="1080" alt="Calibration confirmation" src="https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79" /></a></td></tr>
</table>
</details>

<details>
<summary><b>📁 RTC and Scheduling</b></summary>
<br>

<table>
<tr><th>Screenshot</th><th>Preview</th></tr>
<tr><td><a href="https://github.com/user-attachments/assets/84b06161-d378-4e3f-95e4-43db6a4e8738">RTC Configuration Menu</a></td><td><a href="https://github.com/user-attachments/assets/84b06161-d378-4e3f-95e4-43db6a4e8738"><img width="1920" height="1080" alt="RTC Configuration Menu" src="https://github.com/user-attachments/assets/84b06161-d378-4e3f-95e4-43db6a4e8738" /></a></td></tr>
<tr><td>RTC Update Confirmation</td><td><img width="1920" height="1080" alt="RTC Update Confirmation" src="https://github.com/user-attachments/assets/4dea5c05-1275-438e-912f-3c4a3f9c277c" /></td></tr>
</table>
</details>

<details>
<summary><b>📁 Security and Status</b></summary>
<br>

<table>
<tr><th>Screenshot</th><th>Preview</th></tr>
<tr><td><a href="https://github.com/user-attachments/assets/32448d1f-35ff-4fac-b4f9-898f8db3a4ce">Password entry</a></td><td><a href="https://github.com/user-attachments/assets/32448d1f-35ff-4fac-b4f9-898f8db3a4ce"><img width="1920" height="1080" alt="Password entry" src="https://github.com/user-attachments/assets/32448d1f-35ff-4fac-b4f9-898f8db3a4ce" /></a></td></tr>
</table>
</details>

<details>
<summary><b>📁 System Status Monitoring</b></summary>
<br>

<table>
<tr>
<th>Screenshot</th>
<th>Preview</th>
</tr>
<tr>
<td>Zone Brightness Monitoring</td>
<td><a href="https://github.com/user-attachments/assets/1afde2b2-b917-47de-b241-cb3a01e365b4"><img width="1920" height="1080" alt="Zone Brightness Monitoring" src="https://github.com/user-attachments/assets/1afde2b2-b917-47de-b241-cb3a01e365b4" /></a></td>
</tr>
<tr>
<td>Lighting Schedule Monitoring</td>
<td><a href="https://github.com/user-attachments/assets/5c0414e7-203c-44e0-be5b-37eb4d249cd2"><img width="1920" height="1080" alt="Lighting Schedule Monitoring" src="https://github.com/user-attachments/assets/5c0414e7-203c-44e0-be5b-37eb4d249cd2" /></a></td>
</tr>
<tr>
<td>Fault Status Monitoring</td>
<td><a href="https://github.com/user-attachments/assets/8770d350-d47d-40e3-a205-d6334ba81c53"><img width="1920" height="1080" alt="Fault Status Monitoring" src="https://github.com/user-attachments/assets/8770d350-d47d-40e3-a205-d6334ba81c53" /></a></td>
</tr>
<tr>
<td>Motion Status Monitoring</td>
<td><a href="https://github.com/user-attachments/assets/9476f195-f492-4026-a461-b63505580867"><img width="1920" height="1080" alt="Motion Status Monitoring" src="https://github.com/user-attachments/assets/9476f195-f492-4026-a461-b63505580867" /></a></td>
</tr>
<tr>
<td>Menu Timeout and Automatic Exit</td>
<td><a href="https://github.com/user-attachments/assets/4a78c0b0-0d9b-4b52-b7cf-c2631fb8f031"><img width="989" height="439" alt="Menu Timeout and Automatic Exit" src="https://github.com/user-attachments/assets/4a78c0b0-0d9b-4b52-b7cf-c2631fb8f031" /></a></td>
</tr>
</table>
</details>

<details>
<summary><b>📁 Proteus Simulation</b></summary>
<br>

<table>
<tr><th>Screenshot</th><th>Preview</th></tr>
<tr><td><a href="https://github.com/user-attachments/assets/47634ea4-a6bb-4c2b-9b19-89fc44b859f2">Complete circuit</a></td><td><a href="https://github.com/user-attachments/assets/47634ea4-a6bb-4c2b-9b19-89fc44b859f2"><img width="1920" height="1080" alt="Complete Proteus circuit" src="https://github.com/user-attachments/assets/47634ea4-a6bb-4c2b-9b19-89fc44b859f2" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/089ae81e-7430-4af6-8b6e-bc91f3b2c587">UART status and ADC reading</a></td><td><a href="https://github.com/user-attachments/assets/089ae81e-7430-4af6-8b6e-bc91f3b2c587"><img width="1920" height="1080" alt="UART status and ADC reading" src="https://github.com/user-attachments/assets/089ae81e-7430-4af6-8b6e-bc91f3b2c587" /></a></td></tr>
<tr><td><a href="https://github.com/user-attachments/assets/a945f4b8-c595-40b0-a117-d7ab6e637434">I2C debugger and status telemetry</a></td><td><a href="https://github.com/user-attachments/assets/a945f4b8-c595-40b0-a117-d7ab6e637434"><img width="1920" height="1080" alt="I2C debugger and status telemetry" src="https://github.com/user-attachments/assets/a945f4b8-c595-40b0-a117-d7ab6e637434" /></a></td></tr>
</table>
</details>

<details>
<summary><b>📁 Circular Buffer / Event Logging</b></summary>
<br>

<table>
<tr>
<th>Screenshot</th>
<th>Preview</th>
</tr>
<tr>
<td><a href="https://github.com/user-attachments/assets/88b5428d-3afb-4788-b4c3-a309514e07a1">Operation 6 – LG Menu</a></td>
<td><a href="https://github.com/user-attachments/assets/88b5428d-3afb-4788-b4c3-a309514e07a1"><img width="1920" height="1080" alt="Operation 6 – LG Menu" src="https://github.com/user-attachments/assets/88b5428d-3afb-4788-b4c3-a309514e07a1" /></a></td>
</tr>
<tr>
<td><a href="https://github.com/user-attachments/assets/c1e92a8b-3e0c-4d62-b57f-461c99fe7afe">Circular Buffer Event Records</a></td>
<td>
<a href="https://github.com/user-attachments/assets/c1e92a8b-3e0c-4d62-b57f-461c99fe7afe"><img width="1920" height="1080" alt="Circular Buffer Event Records" src="https://github.com/user-attachments/assets/c1e92a8b-3e0c-4d62-b57f-461c99fe7afe" /></a>
<a href="https://github.com/user-attachments/assets/bac57612-b22f-4d79-90b0-0bc564accd08"><img width="1920" height="1080" alt="Additional Circular Buffer Event Records" src="https://github.com/user-attachments/assets/bac57612-b22f-4d79-90b0-0bc564accd08" /></a>
</td>
</tr>
</table>
</details>

## 🚀 Future Enhancements

- Authenticated MQTT with TLS encryption and private broker.
- Robust Wi-Fi reconnection and offline telemetry buffering.
- JSON telemetry and historical energy analytics.
- Remote control with authenticated MQTT commands.
- Solar-powered lighting and GSM-based fault notifications.
- Physical deployment and measured energy savings.

## 🎓 Learning Outcomes

ARM7 programming, modular Embedded C, GPIO, ADC, RTC, PWM, timers, interrupt handling, LCD and keypad interfacing, serial communication, sensor integration, ESP32 Wi-Fi, MQTT publish-subscribe communication, simulation-to-hardware integration and IoT monitoring.

---

## ✨ Creator

**Keerthana Tabjul**  
ARM7 • Embedded C • ESP32 • Firmware Development • Embedded Systems • IoT

[GitHub Repository](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR)

Turning ideas into embedded solutions through code and hardware.

⭐ If you found this project useful, consider giving it a star on GitHub!
