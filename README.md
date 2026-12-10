
<div align="center">

# 💡 EcoLight Maestro
### RTC-Based Adaptive Smart Street Lighting System with IoT Monitoring

**Smart lighting • Adaptive control • Live IoT telemetry**

![ARM7](https://img.shields.io/badge/ARM7-LPC2129-2563EB?style=for-the-badge)
![Embedded C](https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
![ESP32](https://img.shields.io/badge/ESP32-WiFi-E7352C?style=for-the-badge&logo=espressif)
![MQTT](https://img.shields.io/badge/MQTT-HiveMQ-660066?style=for-the-badge)
![Proteus](https://img.shields.io/badge/Simulation-Proteus-16A34A?style=for-the-badge)

**4 Geographical Lighting Zones · 3 Configurable Thresholds · 4 Brightness Levels**

[Features](#-implemented-features) • [Architecture](#-system-architecture) • [Calibration](#-ldr-threshold-calibration) • [Firmware](#-firmware-source-code) • [ESP32 MQTT](#-esp32-mqtt-gateway) • [Proteus](#-proteus-simulation) • [Screenshots](#-screenshots)

</div>

---

## 📌 Project Overview

EcoLight Maestro is an RTC-based adaptive smart street lighting prototype developed using the LPC2129 ARM7 microcontroller and Embedded C. It controls streetlight brightness based on ambient light intensity, RTC scheduling, and zone-wise motion monitoring.

The system supports four independently managed geographical lighting zones and four brightness levels: 100%, 60%, 30%, and OFF (0%).

A password-protected LCD and keypad interface supports configuration, status monitoring, threshold calibration, and event logging. An ESP32 acts as an IoT gateway, receiving LPC2129 telemetry over UART and publishing it to the HiveMQ MQTT broker for browser-based monitoring.

## ✨ Implemented Features

| Feature | Description |
|---|---|
| Adaptive Lighting | Automatic brightness control using LDR readings |
| RTC Scheduling | Configurable ON/OFF schedule |
| Four Lighting Zones | Zone-wise lighting control |
| Four Brightness Levels | 0%, 30%, 60%, and 100% |
| LDR Calibration | Three configurable ADC thresholds |
| Motion Monitoring | Zone-wise motion monitoring |
| AUTO/MANUAL Mode | Automatic and manual operation |
| LCD and Keypad | Local status, menus, and configuration |
| Password Protection | Protected configuration menus and password change |
| Fault Monitoring | Fault and alarm indication |
| Event Logger | Circular buffer storing up to 10 operations |
| Automatic Timeout | Exit inactive menus and resume normal operation |
| IoT Monitoring | ESP32 Wi-Fi and MQTT integration |
| Live Dashboard | Browser-based monitoring |

## 🏗️ System Architecture

### Four Independent Geographical Lighting Zones

EcoLight Maestro is organized into **four independent lighting zones**. Each zone represents a different geographical location or road area — **not four lanes or four sections of the same road**.

Streetlights belonging to a zone are controlled together, while the LPC2129 manages the four zones through zone-wise lighting logic. Each zone can contain multiple streetlights.

| Zone | Example geographical location |
|---|---|
| Zone 1 | Residential Area |
| Zone 2 | Business District |
| Zone 3 | Industrial Area |
| Zone 4 | Outer Ring Road |

These location names are illustrative examples used to explain the zone concept; they do not indicate deployment at those real-world sites.

### System-Level Architecture

The design separates **local embedded control** from **IoT communication and remote monitoring**:

- **LPC2129 ARM7:** Reads sensor inputs, checks RTC scheduling and operating mode, processes zone-wise motion inputs, controls the four lighting zones, updates the LCD, and handles local fault/event functions.
- **ESP32 gateway:** Receives telemetry from LPC2129 over UART, connects to Wi-Fi, and publishes system information to MQTT.
- **HiveMQ and web dashboard:** MQTT distributes published telemetry to subscribed dashboard clients. The LPC2129 is responsible for local lighting decisions.

```mermaid
flowchart TB
    subgraph LOCATIONS["Four independent geographical locations"]
        Z1["Zone 1<br/>Residential Area<br/>Streetlights"]
        Z2["Zone 2<br/>Business District<br/>Streetlights"]
        Z3["Zone 3<br/>Industrial Area<br/>Streetlights"]
        Z4["Zone 4<br/>Outer Ring Road<br/>Streetlights"]
    end

    subgraph CONTROL["Local sensing and embedded control"]
        LDR["LDR sensor / ADC"]
        RTC["RTC schedule"]
        MOTION["Zone-wise motion inputs"]
        UI["LCD and keypad"]
        LPC["LPC2129 ARM7<br/>Embedded C control"]
        LDR --> LPC
        RTC --> LPC
        MOTION --> LPC
        UI <--> LPC
        LPC --> Z1
        LPC --> Z2
        LPC --> Z3
        LPC --> Z4
    end

    subgraph IOT["IoT telemetry and remote monitoring"]
        ESP["ESP32 gateway"]
        WIFI["Wi-Fi"]
        MQTT["HiveMQ MQTT broker"]
        DASH["Web dashboard"]
        LPC -->|"UART telemetry"| ESP
        ESP --> WIFI --> MQTT --> DASH
    end
```

### Main Controller – LPC2129 ARM7

- Reads LDR values through ADC.
- Reads RTC time and date and evaluates the lighting schedule.
- Processes motion inputs for the four zones.
- Controls the four geographical lighting zones.
- Updates LCD/keypad menus and monitors faults.
- Sends telemetry through UART.

### IoT Gateway – ESP32

- Receives UART data from LPC2129.
- Connects to Wi-Fi.
- Publishes telemetry to HiveMQ using MQTT.
- Maintains MQTT connectivity and forwards telemetry to subscribed clients.

## ⚙️ Working Principle

1. LPC2129 reads ambient light intensity through ADC.
2. RTC provides current time and date.
3. The scheduler checks the configured lighting schedule.
4. Firmware evaluates ADC values against configured thresholds.
5. Motion inputs are monitored for the four lighting zones.
6. The controller updates brightness and zone outputs.
7. LCD displays system status.
8. Telemetry is transmitted to ESP32 through UART.
9. ESP32 publishes information to HiveMQ MQTT broker.
10. The web dashboard displays available system information.

## 🔄 Firmware Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Initialize LPC2129 Peripherals]
    B --> C[Read LDR ADC Value]
    C --> D[Read RTC Time and Date]
    D --> E[Check Lighting Schedule]
    E --> F[Read Motion Inputs]
    F --> G{AUTO or MANUAL Mode?}
    G -->|AUTO| H[Evaluate ADC Thresholds]
    G -->|MANUAL| I[Use Manual Brightness]
    H --> J[Determine Brightness Level]
    I --> J
    J --> K[Update Four Lighting Zones]
    K --> L[Update LCD Status]
    L --> M[Check Fault and Alarm]
    M --> N[Send UART Telemetry]
    N --> O[ESP32 Publishes MQTT Data]
    O --> P[Update Dashboard]
    P --> C
```

## 🖥️ Local Configuration and Status Interface

The LCD and keypad provide local access to system functions:

- View system status, date, and time.
- Configure RTC ON/OFF scheduling.
- Change AUTO/MANUAL operating mode.
- Configure LDR thresholds.
- Monitor four lighting zones and motion status.
- Check fault and alarm information.
- Change password and view event logger information.
- Exit the menu.

If the user does not provide input within the configured time limit, the system exits the menu and resumes normal operation.

Example LCD message:

```text
TIME LIMIT OVER
RESUMING...
```

## 🌗 LDR Threshold Calibration

The system uses a 10-bit ADC with a range of 0–1023.

| Threshold | Example Value |
|---|---:|
| T100 | 300 |
| T60 | 600 |
| T30 | 850 |

### Brightness Decision Logic

| ADC Condition | Brightness |
|---|---:|
| ADC ≤ T100 | 100% |
| T100 < ADC ≤ T60 | 60% |
| T60 < ADC ≤ T30 | 30% |
| ADC > T30 | 0% (OFF) |

Intended threshold order: `T100 < T60 < T30`.

### Illustrative C Logic

```c
if (adc_value <= T100)
{
    brightness = 100;
}
else if ((adc_value > T100) && (adc_value <= T60))
{
    brightness = 60;
}
else if ((adc_value > T60) && (adc_value <= T30))
{
    brightness = 30;
}
else
{
    brightness = 0;
}
```

This is illustrative logic; refer to `brightness.c` for the exact implementation. ADC interpretation depends on the LDR voltage-divider orientation and calibration.

### Calibration Workflow

1. Enter the password-protected configuration menu.
2. Select LDR threshold calibration.
3. Enter the required threshold values.
4. Save the updated configuration.
5. LCD displays `CAL UPDATED`.
6. Updated thresholds are used by the lighting control logic.

The firmware includes EEPROM-related storage functionality. Persistence across power cycles should be verified against the actual implementation.

## 🧪 Example System Status Output

```text
========== ECOLIGHT STATUS ==========

TIME: 18:00:30
DATE: 16/05/2026
MODE: AUTO
ON TIME: 18:00
OFF TIME: 06:00
ADC: 341

THRESHOLDS:
T100=300
T60=600
T30=850

DISPLAY B: 60%

ZONE BRIGHTNESS:
Z1=60%
Z2=60%
Z3=60%
Z4=60%

MOTION:
Z1=0
Z2=0
Z3=0
Z4=0

FAULT: NO FAULT
ALARM: IDLE
```

Additional example messages: `CAL UPDATED`, `ON TIME SAVED`.

| ADC Value | Example Displayed Brightness |
|---:|---:|
| 341 | 60% |
| 682 | 30% |

These are example readings and outputs, not measured energy-saving results.

## 🔌 LPC2129 Peripherals and Interfaces

| Peripheral / Interface | Purpose |
|---|---|
| GPIO | Digital input/output control |
| ADC | LDR sensor reading |
| RTC | Date and time scheduling |
| PWM / Timers | Brightness control and timing |
| EINT0 | External interrupt handling |
| UART | Communication with ESP32 |
| SPI / Shift Register | Lighting-zone output control |
| I2C | EEPROM-related communication |
| LCD | Local system display |
| Keypad | Configuration and navigation |

---

# 💻 Firmware Source Code

Repository: [Smart-Street-Light-RTC-LDR](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR)

### Main Application

| File | Responsibility |
|---|---|
| [main.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/main.c) | Main program entry point |
| [app.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/app.c) | Application logic |
| [app.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/app.h) | Application declarations |
| [streetlight.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/streetlight.c) | Streetlight control |
| [streetlight.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/streetlight.h) | Streetlight declarations |

### ADC and Brightness

- [adc.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/adc.c) / [adc.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/adc.h) — ADC configuration and reading.
- [brightness.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/brightness.c) / [brightness.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/brightness.h) — brightness decision logic.
- [pwm.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/pwm.c) / [pwm.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/pwm.h) — PWM-related control.
- [led.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/led.c) / [led.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/led.h) — LED control.

### RTC and Scheduling

- [rtc.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/rtc.c) / [rtc.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/rtc.h) — RTC handling.
- [scheduler.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/scheduler.c) / [scheduler.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/scheduler.h) — lighting schedule.
- [date_utils.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/date_utils.c) / [date_utils.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/date_utils.h) — date utilities.

### Motion, Fault and Alarm

- [motion.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/motion.c) / [motion.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/motion.h) — motion input handling.
- [fault.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/fault.c) / [fault.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/fault.h) — fault monitoring.
- [alarm.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/alarm.c) / [alarm.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/alarm.h) — alarm handling.

### LCD, Keypad and UI

- [lcd.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/lcd.c) / [lcd.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/lcd.h) — LCD interface.
- [kpm.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/kpm.c) / [kpm.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/kpm.h) — keypad interface.
- [ui_mannager.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/ui_mannager.c) / [ui_mannager.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/ui_mannager.h) — user-interface management.

### Configuration, Storage and I2C

- [config.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/config.c) / [config.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/config.h) — configuration handling.
- [config_storage.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/config_storage.c) / [config_storage.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/config_storage.h) — configuration storage.
- [eeprom.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/eeprom.c) / [eeprom.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/eeprom.h) — EEPROM communication.
- [i2c.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/i2c.c) / [i2c.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/i2c.h) — I2C communication.

### Event Logger and Communication

- [event_logger.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/event_logger.c) / [event_logger.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/event_logger.h) — circular-buffer event logging.
- [uart_monitor.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/uart_monitor.c) / [uart_monitor.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/uart_monitor.h) — UART monitoring.
- [soft_uart.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/soft_uart.c) / [soft_uart.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/soft_uart.h) — software UART.

### SPI, Zones, Timers and Pin Configuration

- [spi_shift.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/spi_shift.c) / [spi_shift.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/spi_shift.h) — shift-register communication.
- [zone_light_spi.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/zone_light_spi.c) / [zone_light_spi.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/zone_light_spi.h) — zone lighting interface.
- [delay.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/delay.c) / [delay.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/delay.h) — delay functions.
- [timer.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/timer.c) / [timer.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/timer.h) — timer functions.
- [eint.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/eint.c) / [eint.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/eint.h) — external interrupts.
- [pin_connect_block.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/pin_connect_block.c) / [pin_connect_block.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/pin_connect_block.h) — pin configuration.

Supporting headers include `adc_defines.h`, `defines.h`, `kpm_defines.h`, `lcd_defines.h`, `i2c_defines.h`, `pin_fun_defines.h`, `types.h`, and `britness.h`.

---

# 🌐 ESP32 MQTT Gateway

The ESP32 is the IoT communication gateway between LPC2129 and the MQTT broker.

- [ESP32 firmware folder](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/tree/main/smart_streetlight_mqtt)
- [smart_streetlight_mqtt.ino](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/smart_streetlight_mqtt/smart_streetlight_mqtt.ino)

### Libraries

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
```

Configure your own Wi-Fi credentials before uploading. **Never commit personal Wi-Fi passwords or private credentials to GitHub.**

### MQTT Configuration

| Parameter | Configuration |
|---|---|
| Main Controller | LPC2129 |
| IoT Gateway | ESP32 |
| Communication | UART |
| UART Baud Rate | 9600 |
| MQTT Broker | `broker.hivemq.com` |
| MQTT Port | 1883 |
| MQTT Topic | `esp32/a7a9f4/streetlight` |
| MQTT QoS | 0 |
| MQTT Library | PubSubClient |

The demonstration uses the public HiveMQ broker over TCP port 1883. This is suitable for demonstration, not secure production deployment.

```mermaid
flowchart LR
    A[LPC2129] -->|UART 9600| B[ESP32]
    B -->|Wi-Fi| C[HiveMQ MQTT Broker]
    C -->|MQTT subscription| D[Web Dashboard]
```

### Live Dashboard

- [🌐 Open EcoLight Maestro Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html)
- [📄 Dashboard HTML source](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/mqtt_dashboard/ecolight.html)

## 🔬 Proteus Simulation

The LPC2129 firmware is simulated using Proteus Design Suite.

| File | Description |
|---|---|
| [mini_project.pdsprj](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/proteus_simulation/mini_project.pdsprj) | Proteus simulation project |
| [Street_Light.hex](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/proteus_simulation/Street_Light.hex) | LPC2129 program HEX file |

[📂 Proteus simulation folder](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/tree/main/proteus_simulation)

### How to Run

1. Download `mini_project.pdsprj` and `Street_Light.hex`.
2. Open the project using Proteus Design Suite.
3. Configure the LPC2129 program file path to the HEX file.
4. Configure COMPIM with the appropriate COM port.
5. Set serial communication to 9600 baud, 8N1.
6. Start the simulation and observe controller operation.

GitHub does not execute Proteus projects in the browser. Download the project and open it using Proteus Design Suite.

## 🛠️ Tools and Technologies

| Tool / Technology | Purpose |
|---|---|
| Keil µVision | LPC2129 firmware development |
| Embedded C | Main controller firmware |
| LPC2129 ARM7 | Main microcontroller |
| Proteus | Circuit design and simulation |
| COMPIM / Virtual Terminal | Serial communication and UART debugging |
| I2C Debugger | I2C monitoring |
| Flash Magic | Microcontroller programming |
| Arduino IDE | ESP32 firmware development |
| ESP32 | Wi-Fi and MQTT gateway |
| WiFi.h / PubSubClient | Wi-Fi and MQTT libraries |
| HiveMQ | MQTT broker |
| HTML / CSS / JavaScript | Web dashboard |
| Git / GitHub | Version control |

## 📁 Project Structure

```text
Smart-Street-Light-RTC-LDR/
├── README.md
├── main.c, app.c, app.h
├── adc.c, adc.h
├── brightness.c, brightness.h
├── rtc.c, rtc.h
├── scheduler.c, scheduler.h
├── motion.c, motion.h
├── fault.c, fault.h
├── alarm.c, alarm.h
├── lcd.c, lcd.h
├── kpm.c, kpm.h
├── ui_mannager.c, ui_mannager.h
├── config.c, config.h
├── config_storage.c, config_storage.h
├── eeprom.c, eeprom.h
├── i2c.c, i2c.h
├── event_logger.c, event_logger.h
├── uart_monitor.c, uart_monitor.h
├── soft_uart.c, soft_uart.h
├── spi_shift.c, spi_shift.h
├── zone_light_spi.c, zone_light_spi.h
├── pwm.c, pwm.h
├── led.c, led.h
├── timer.c, timer.h
├── delay.c, delay.h
├── eint.c, eint.h
├── pin_connect_block.c, pin_connect_block.h
├── proteus_simulation/
│   ├── mini_project.pdsprj
│   └── Street_Light.hex
├── smart_streetlight_mqtt/
│   └── smart_streetlight_mqtt.ino
└── mqtt_dashboard/
    └── ecolight.html
```

This is a representative tree of the documented source and project files. Check the repository for the latest exact file list and any additional headers or Keil project files.

## 🚀 How to Run the Project

### 1. Clone the Repository

```bash
git clone https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR.git
cd Smart-Street-Light-RTC-LDR
```

### 2. Open Proteus

Open `proteus_simulation/mini_project.pdsprj` in Proteus Design Suite.

### 3. Configure the LPC2129 HEX

Select `proteus_simulation/Street_Light.hex` as the LPC2129 program file.

### 4. Configure Serial Communication

Configure COMPIM, select the appropriate COM port, and set 9600 baud, 8 data bits, no parity, and 1 stop bit (8N1).

### 5. Configure ESP32

Open `smart_streetlight_mqtt/smart_streetlight_mqtt.ino` in Arduino IDE. Set your own Wi-Fi credentials and upload to ESP32.

### 6. Run and Monitor

Start Proteus, verify serial communication with the ESP32 gateway, and open the [live dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html).

## 🔄 Circular Buffer Based Event Logging

The event logger stores up to 10 operations in a fixed-size circular buffer. When the buffer is full, new entries overwrite the oldest entries according to the circular-buffer mechanism.

```mermaid
flowchart LR
    A[Entry 1] --> B[Entry 2]
    B --> C[Entry 3]
    C --> D[...]
    D --> E[Entry 10]
    E -->|Wrap Around| A
```

### Advantages

- Fixed memory allocation.
- Efficient event storage.
- No dynamic memory allocation required.
- Continuous event logging with wrap-around indexing.

Related files: [event_logger.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/event_logger.c), [event_logger.h](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/event_logger.h), and [ui_mannager.c](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/ui_mannager.c).

## 🎥 Project Demonstration

<details>
<summary><b>▶️ Short EcoLight Maestro project video</b></summary>

[▶️ Watch Short Project Demonstration](https://github.com/user-attachments/assets/dc815a2c-ce4e-4d2b-80aa-f868e73bf7fb)

</details>

<details>
<summary><b>▶️ Complete 18-minute project demonstration</b></summary>

[▶️ Watch Full Project Demonstration on YouTube](https://youtu.be/20IpW8f-O2k?si=2OFNWbbGVFbVPNTW)

</details>

## 📸 Screenshots

All screenshots are collapsed by default. Click each title to view its images.

<details>
<summary><b>🖥️ LCD Display</b></summary>

![LCD Display](https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f)

</details>

<details>
<summary><b>🌐 Live IoT Dashboard – Desktop ADC Monitoring</b></summary>

![Desktop ADC Monitoring](https://github.com/user-attachments/assets/a10d960f-0eda-4956-b947-1c2d21d055e9)

</details>

<details>
<summary><b>💡 Four-Zone Brightness Monitoring</b></summary>

![Four-Zone Brightness](https://github.com/user-attachments/assets/b5dac66a-4d4a-4710-b2e7-738390e8ad52)

</details>

<details>
<summary><b>📊 Dashboard System Status</b></summary>

![Dashboard Status 1](https://github.com/user-attachments/assets/add6213d-d0d0-4940-b395-608a62545e57)

![Dashboard Status 2](https://github.com/user-attachments/assets/b80ec047-4dcb-4a6e-8456-513834057a4e)

</details>

<details>
<summary><b>📱 Mobile Dashboard</b></summary>

![Mobile Dashboard](https://github.com/user-attachments/assets/61332b94-6881-4190-a255-e95f2034e0c3)

</details>

<details>
<summary><b>🌗 LDR Threshold Calibration</b></summary>

![Threshold 1](https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750)

![Threshold 2](https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e)

![Threshold 3](https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be)

![Threshold 4](https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091)

![Threshold 5](https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79)

</details>

<details>
<summary><b>⏰ RTC Scheduling</b></summary>

![RTC Scheduling 1](https://github.com/user-attachments/assets/84b06161-d378-4e3f-95e4-43db6a4e8738)

![RTC Scheduling 2](https://github.com/user-attachments/assets/4dea5c05-1275-438e-912f-3c4a3f9c277c)

</details>

<details>
<summary><b>🔐 Password Protection</b></summary>

![Password Protection](https://github.com/user-attachments/assets/32448d1f-35ff-4fac-b4f9-898f8db3a4ce)

</details>

<details>
<summary><b>⚙️ System Status and Configuration – STS Menu</b></summary>

![STS Menu 1](https://github.com/user-attachments/assets/1afde2b2-b917-47de-b241-cb3a01e365b4)

![STS Menu 2](https://github.com/user-attachments/assets/5c0414e7-203c-44e0-be5b-37eb4d249cd2)

![STS Menu 3](https://github.com/user-attachments/assets/8770d350-d47d-40e3-a205-d6334ba81c53)

![STS Menu 4](https://github.com/user-attachments/assets/9476f195-f492-4026-a461-b63505580867)

![STS Menu 5](https://github.com/user-attachments/assets/4a78c0b0-0d9b-4b52-b7cf-c2631fb8f031)

</details>

<details>
<summary><b>🔬 Proteus Simulation</b></summary>

![Proteus Simulation 1](https://github.com/user-attachments/assets/47634ea4-a6bb-4c2b-9b19-89fc44b859f2)

![Proteus Simulation 2](https://github.com/user-attachments/assets/089ae81e-7430-4af6-8b6e-bc91f3b2c587)

![Proteus Simulation 3](https://github.com/user-attachments/assets/a945f4b8-c595-40b0-a117-d7ab6e637434)

</details>

<details>
<summary><b>🔄 Circular Buffer Event Logger</b></summary>

![Circular Buffer 1](https://github.com/user-attachments/assets/88b5428d-3afb-4788-b4c3-a309514e07a1)

![Circular Buffer 2](https://github.com/user-attachments/assets/c1e92a8b-3e0c-4d62-b57f-461c99fe7afe)

![Circular Buffer 3](https://github.com/user-attachments/assets/bac57612-b22f-4d79-90b0-0bc564accd08)

</details>

## 🌐 Live IoT Dashboard

The EcoLight Maestro dashboard provides browser-based monitoring of available system information:

- Live ADC readings and configured threshold values.
- Four-zone brightness information.
- System operating mode and RTC scheduling information.
- Motion status, fault, and alarm information.

[🌐 Open Live EcoLight Maestro Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html)

[📄 View Dashboard Source Code](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR/blob/main/mqtt_dashboard/ecolight.html)

## 🔮 Future Enhancements

- Secure MQTT communication using TLS.
- MQTT authentication and private broker deployment.
- Improved Wi-Fi reconnection and offline data buffering.
- Historical telemetry storage and analytics.
- Authenticated remote configuration.
- Solar-powered streetlight integration.
- GSM-based fault notifications.
- Physical streetlight deployment and measured energy-saving evaluation.

## 🎯 Learning Outcomes

- ARM7 LPC2129 microcontroller programming.
- Embedded C and modular firmware development.
- ADC-based sensor interfacing.
- RTC scheduling and time management.
- PWM and timer-based control.
- GPIO and external interrupt handling.
- LCD and keypad interfacing.
- SPI, I2C, and UART communication.
- EEPROM-related storage and circular buffers.
- ESP32 Wi-Fi connectivity and MQTT publish-subscribe communication.
- HiveMQ integration and HTML dashboard development.
- Proteus simulation and hardware-software integration.
- Git and GitHub version control.

---

## 👩‍💻 Developed By

**Keerthana Tabjul**

Embedded Systems | ARM7 | Embedded C | IoT | ESP32 | MQTT

**GitHub Profile:** [keerthanatabjul-hub](https://github.com/keerthanatabjul-hub)

**Project Repository:** [EcoLight Maestro – Smart Street Light RTC LDR](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR)

*Turning ideas into embedded solutions through code and hardware.*
