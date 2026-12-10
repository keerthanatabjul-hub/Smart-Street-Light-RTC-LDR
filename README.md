
<div align="center">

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

[Features](#-implemented-features) •
[Architecture](#-system-architecture) •
[Calibration](#-user-configurable-ldr-threshold-calibration) •
[Demonstration](#-project-demonstration) •
[Screenshots](#-screenshots)

</div>

---

## 📌 Project Overview

EcoLight Maestro is an RTC-based adaptive smart street lighting system developed using the LPC2129 ARM7 microcontroller and Embedded C.

The system automatically controls streetlight brightness based on ambient light intensity, RTC scheduling, and zone-wise motion monitoring.

It supports four lighting zones with four brightness levels:

- 100% brightness
- 60% brightness
- 30% brightness
- 0% brightness (OFF)

The system provides a password-protected LCD and keypad interface for configuration, status monitoring, threshold calibration, and event logging.

An ESP32 acts as an IoT gateway, receiving UART telemetry from the LPC2129 and publishing data to the HiveMQ MQTT broker. A web dashboard displays live system information.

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
| LCD Interface | Real-time status and configuration |
| Keypad Interface | Menu navigation and configuration |
| Password Protection | Protected configuration menus |
| Password Change | Change existing password |
| Fault Monitoring | Fault and alarm indication |
| Event Logger | Circular buffer storing up to 10 operations |
| Automatic Timeout | Automatic exit from inactive menus |
| IoT Monitoring | ESP32 Wi-Fi and MQTT integration |
| Live Dashboard | Browser-based monitoring |

## 🏗️ System Architecture

```mermaid
flowchart TD
    A[LDR Sensor] --> B[LPC2129 ARM7]
    C[RTC Module] --> B
    D[Motion Sensors] --> B
    E[Keypad] --> B

    B --> F[LCD Display]
    B --> G[Four Lighting Zones]
    B --> H[Fault and Alarm]
    B --> I[UART Communication]

    I --> J[ESP32 Gateway]
    J --> K[Wi-Fi]
    K --> L[HiveMQ MQTT Broker]
    L --> M[Web Dashboard]
    L --> N[Mobile Monitoring]
```

### Main Controller – LPC2129 ARM7

- Reads ADC values from the LDR sensor.
- Reads RTC time and date.
- Evaluates the lighting schedule.
- Processes motion inputs.
- Controls four lighting zones.
- Updates LCD and keypad menus.
- Monitors faults.
- Sends telemetry through UART.

### IoT Gateway – ESP32

- Receives UART data from LPC2129.
- Connects to Wi-Fi.
- Publishes telemetry to HiveMQ using MQTT.
- Maintains MQTT connectivity.
- Sends data to the live web dashboard.

## ⚙️ Working Principle

1. LPC2129 reads ambient light intensity through ADC.
2. RTC provides the current time and date.
3. Scheduler checks the configured lighting schedule.
4. Firmware evaluates ADC values against configured thresholds.
5. Motion inputs are monitored for four lighting zones.
6. Controller updates brightness and zone outputs.
7. LCD displays current system status.
8. Telemetry is transmitted to ESP32 through UART.
9. ESP32 publishes information to HiveMQ MQTT broker.
10. Web dashboard displays live system information.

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

The LCD and keypad provide a local interface to interact with the streetlight controller.

Available operations include:

- View system status.
- Configure RTC scheduling.
- Change operating mode.
- Configure LDR thresholds.
- Monitor four lighting zones.
- View motion status.
- Check fault and alarm information.
- Change password.
- View event logger information.
- Exit the menu.

## 📊 System Status Monitoring

The system status menu provides:

- Current date and time.
- AUTO/MANUAL operating mode.
- Configured ON/OFF schedule.
- ADC value.
- Current brightness level.
- Four-zone brightness status.
- Motion status.
- Fault status.
- Alarm status.

## ⏱️ Automatic Menu Timeout and System Resumption

If the user does not provide input within the configured time limit, the system exits the menu and resumes normal operation.

LCD message:

```text
TIME LIMIT OVER
RESUMING...
```

## 🌗 User-Configurable LDR Threshold Calibration

The system uses a 10-bit ADC with a range of 0–1023.

Three configurable thresholds determine brightness:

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

Intended threshold order:

```text
T100 < T60 < T30
```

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

This is an illustrative representation. Refer to the actual firmware in `brightness.c` for the exact implementation.

### Brightness Calibration Figure

<details>
<summary><b>🌗 Click to view LDR threshold calibration screenshots</b></summary>

![Threshold Calibration 1](https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750)

![Threshold Calibration 2](https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e)

![Threshold Calibration 3](https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be)

![Threshold Calibration 4](https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091)

![Threshold Calibration 5](https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79)

</details>

### Calibration Workflow

1. Enter the password-protected configuration menu.
2. Select LDR threshold calibration.
3. Enter the required threshold values.
4. Save the updated configuration.
5. LCD displays `CAL UPDATED`.
6. Updated thresholds are used by the lighting control logic.

The firmware includes EEPROM-related storage functionality. Persistence across power cycles should be verified against the actual implementation.

## 🧪 Demonstrated Simulation Results

Example telemetry:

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

Additional demonstrated messages:

```text
CAL UPDATED
ON TIME SAVED
```

| ADC Value | Displayed Brightness |
|---:|---:|
| 341 | 60% |
| 682 | 30% |

## 🔌 LPC2129 Peripherals and Interfaces

| Peripheral | Purpose |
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

## 🌐 ESP32 and MQTT Integration

The ESP32 works as an IoT communication gateway between LPC2129 and the MQTT broker.

### Communication Flow

1. LPC2129 generates system telemetry.
2. UART transmits information at 9600 baud.
3. ESP32 receives UART data.
4. ESP32 connects to Wi-Fi.
5. ESP32 publishes telemetry to HiveMQ.
6. Dashboard subscribes to the MQTT topic.
7. Live information is displayed in the browser.

### MQTT Publish–Subscribe Flow

```mermaid
flowchart LR
    A[LPC2129] -->|UART 9600| B[ESP32]
    B -->|Wi-Fi| C[HiveMQ MQTT Broker]
    C -->|MQTT Subscription| D[Web Dashboard]
    C -->|MQTT Subscription| E[Mobile Client]
```

### MQTT Configuration

| Parameter | Configuration |
|---|---|
| Microcontroller | LPC2129 |
| IoT Gateway | ESP32 |
| Communication | UART |
| UART Baud Rate | 9600 |
| MQTT Broker | broker.hivemq.com |
| MQTT Port | 1883 |
| MQTT Topic | esp32/a7a9f4/streetlight |
| MQTT QoS | 0 |
| MQTT Library | PubSubClient |
| Dashboard | HTML / JavaScript |

The demonstration uses the public HiveMQ broker over TCP port 1883. This is suitable for demonstration, not secure production deployment.

### Example Telemetry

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

## 🛠️ Tools and Technologies

| Tool / Technology | Purpose |
|---|---|
| Keil µVision | LPC2129 firmware development |
| Embedded C | Main controller firmware |
| LPC2129 ARM7 | Main microcontroller |
| Proteus | Circuit design and simulation |
| COMPIM | Serial communication |
| Virtual Terminal | UART debugging |
| I2C Debugger | I2C monitoring |
| Flash Magic | Microcontroller programming |
| Arduino IDE | ESP32 firmware development |
| ESP32 | Wi-Fi and MQTT gateway |
| WiFi.h | Wi-Fi connectivity |
| PubSubClient | MQTT communication |
| HiveMQ | MQTT broker |
| HTML / CSS / JavaScript | Web dashboard |
| Git / GitHub | Version control |

## 📁 Project Structure

```text
Smart-Street-Light-RTC-LDR/
│
├── README.md
├── .gitignore
│
├── main.c
├── app.c
├── app.h
├── adc.c
├── adc.h
├── alarm.c
├── alarm.h
├── brightness.c
├── brightness.h
├── config.c
├── config.h
├── config_storage.c
├── config_storage.h
├── date_utils.c
├── date_utils.h
├── delay.c
├── delay.h
├── eeprom.c
├── eeprom.h
├── eint.c
├── eint.h
├── event_logger.c
├── event_logger.h
├── fault.c
├── fault.h
├── i2c.c
├── i2c.h
├── kpm.c
├── kpm.h
├── lcd.c
├── lcd.h
├── led.c
├── led.h
├── motion.c
├── motion.h
├── pin_connect_block.c
├── pin_connect_block.h
├── pwm.c
├── pwm.h
├── rtc.c
├── rtc.h
├── scheduler.c
├── scheduler.h
├── soft_uart.c
├── soft_uart.h
├── spi_shift.c
├── spi_shift.h
├── streetlight.c
├── streetlight.h
├── timer.c
├── timer.h
├── uart_monitor.c
├── uart_monitor.h
├── ui_mannager.c
├── ui_mannager.h
├── zone_light_spi.c
├── zone_light_spi.h
│
├── adc_defines.h
├── defines.h
├── kpm_defines.h
├── lcd_defines.h
├── i2c_defines.h
├── pin_fun_defines.h
├── types.h
├── britness.h
│
├── Startup.s
├── Smart_Street_Light.lnp
├── Smart_Street_Light.sct
├── Smart_Street_Light.uvproj
├── Street_Light.lnp
├── Street_Light.sct
│
├── proteus_simulation/
│   ├── mini_project.pdsprj
│   └── Street_Light.hex
│
├── smart_streetlight_mqtt/
│   └── smart_streetlight_mqtt.ino
│
└── mqtt_dashboard/
    └── ecolight.html
```

## 🧩 Firmware File Information

| File | Responsibility |
|---|---|
| main.c | Main program entry point |
| app.c / app.h | Application logic |
| adc.c / adc.h | ADC configuration and reading |
| brightness.c / brightness.h | Brightness decision logic |
| rtc.c / rtc.h | RTC handling |
| scheduler.c / scheduler.h | Lighting schedule |
| motion.c / motion.h | Motion input handling |
| fault.c / fault.h | Fault monitoring |
| alarm.c / alarm.h | Alarm handling |
| lcd.c / lcd.h | LCD interface |
| kpm.c / kpm.h | Keypad interface |
| pwm.c / pwm.h | PWM-related control |
| i2c.c / i2c.h | I2C communication |
| eeprom.c / eeprom.h | EEPROM communication |
| config.c / config.h | Configuration handling |
| config_storage.c / config_storage.h | Configuration storage |
| event_logger.c / event_logger.h | Circular buffer event logging |
| uart_monitor.c / uart_monitor.h | UART monitoring |
| soft_uart.c / soft_uart.h | Software UART |
| spi_shift.c / spi_shift.h | Shift-register communication |
| zone_light_spi.c / zone_light_spi.h | Zone lighting interface |
| ui_mannager.c / ui_mannager.h | User-interface management |
| date_utils.c / date_utils.h | Date utilities |
| delay.c / delay.h | Delay functions |
| timer.c / timer.h | Timer functions |
| pin_connect_block.c / pin_connect_block.h | Pin configuration |
| streetlight.c / streetlight.h | Streetlight control |
| led.c / led.h | LED control |

## 📡 ESP32 MQTT Gateway Firmware

**Location:**

```text
smart_streetlight_mqtt/smart_streetlight_mqtt.ino
```

The ESP32 firmware handles:

- Wi-Fi connection.
- UART data reception.
- MQTT broker connection.
- MQTT topic publishing.
- Reconnection handling.
- Telemetry forwarding.

### Libraries

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
```

Configure your own Wi-Fi credentials before uploading.

**Never upload personal Wi-Fi passwords or private credentials to GitHub.**

## 📄 Supporting Headers

- `adc_defines.h`
- `defines.h`
- `kpm_defines.h`
- `lcd_defines.h`
- `i2c_defines.h`
- `pin_fun_defines.h`
- `types.h`
- `britness.h`

## 🧰 Keil Project and Generated Files

- `Smart_Street_Light.uvproj`
- `Smart_Street_Light.lnp`
- `Smart_Street_Light.sct`
- `Street_Light.lnp`
- `Street_Light.sct`
- `Startup.s`

Keil may also generate intermediate files such as `.crf` and `.d`.

## 🚀 How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR.git
```

### Step 2: Open Proteus Simulation

Open:

```text
proteus_simulation/mini_project.pdsprj
```

### Step 3: Configure LPC2129 HEX File

Select:

```text
Street_Light.hex
```

Configure it as the LPC2129 program file in Proteus.

### Step 4: Configure Serial Communication

- Configure COMPIM.
- Select the appropriate COM port.
- Set baud rate to 9600.
- Configure 8 data bits, no parity, and 1 stop bit (8N1).

### Step 5: Configure ESP32

Open:

```text
smart_streetlight_mqtt/smart_streetlight_mqtt.ino
```

Configure Wi-Fi credentials and upload using Arduino IDE.

### Step 6: Start Simulation

Start Proteus and verify serial communication with ESP32.

### Step 7: Open Live Dashboard

[🌐 Open EcoLight Maestro Live IoT Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html)

## 🔄 Circular Buffer Based Event Logging

The project includes a fixed-size circular buffer for event logging.

The event logger stores up to 10 operations.

When the buffer becomes full, new entries overwrite the oldest entries according to the circular-buffer mechanism.

### Circular Buffer Concept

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
- Supports continuous event logging.
- Reuses memory through wrap-around indexing.

### Circular Buffer Architecture

<details>
<summary><b>🔄 Click to view circular buffer screenshots</b></summary>

![Circular Buffer 1](https://github.com/user-attachments/assets/88b5428d-3afb-4788-b4c3-a309514e07a1)

![Circular Buffer 2](https://github.com/user-attachments/assets/c1e92a8b-3e0c-4d62-b57f-461c99fe7afe)

![Circular Buffer 3](https://github.com/user-attachments/assets/bac57612-b22f-4d79-90b0-0bc564accd08)

</details>

### Related Firmware Files

- `event_logger.c`
- `event_logger.h`
- `ui_mannager.c`

## 🎥 Project Demonstration

<details>
<summary><b>▶️ Click here to watch the short EcoLight Maestro project video</b></summary>

[▶️ Watch Short Project Demonstration](https://github.com/user-attachments/assets/dc815a2c-ce4e-4d2b-80aa-f868e73bf7fb)

</details>

<details>
<summary><b>▶️ Click here to watch the complete 18-minute project demonstration</b></summary>

[▶️ Watch Full Project Demonstration on YouTube](https://youtu.be/20IpW8f-O2k?si=2OFNWbbGVFbVPNTW)

</details>

## 📸 Screenshots

All screenshots below are collapsed by default. Click a title to view its images.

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

The EcoLight Maestro dashboard provides browser-based monitoring of the streetlight system.

It displays:

- Live ADC readings.
- Configured threshold values.
- Four-zone brightness information.
- System operating mode.
- RTC scheduling information.
- Motion status.
- Fault and alarm information.

[🌐 Open Live EcoLight Maestro Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html)

## 🔮 Future Enhancements

- Secure MQTT communication using TLS.
- MQTT authentication and private broker deployment.
- Improved Wi-Fi reconnection and offline data buffering.
- Historical telemetry storage and analytics.
- Authenticated remote configuration.
- Solar-powered streetlight integration.
- GSM-based fault notifications.
- Physical streetlight deployment and energy-saving measurements.

## 🎯 Learning Outcomes

Through this project, I gained practical experience in:

- ARM7 LPC2129 microcontroller programming.
- Embedded C and modular firmware development.
- ADC-based sensor interfacing.
- RTC scheduling and time management.
- PWM and timer-based control.
- GPIO and external interrupt handling.
- LCD and keypad interfacing.
- SPI, I2C, and UART communication.
- EEPROM-related storage.
- Circular buffer implementation.
- ESP32 Wi-Fi connectivity.
- MQTT publish-subscribe communication.
- HiveMQ integration.
- HTML-based IoT dashboard development.
- Proteus simulation and hardware-software integration.
- Git and GitHub project management.

---

## 👩‍💻 Developed By

**Keerthana Tabjul**

Embedded Systems | ARM7 | Embedded C | IoT | ESP32 | MQTT

**GitHub:** [keerthanatabjul-hub](https://github.com/keerthanatabjul-hub)

**Project Repository:** [EcoLight Maestro – Smart Street Light RTC LDR](https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR)

*Turning ideas into embedded solutions through code and hardware.*
