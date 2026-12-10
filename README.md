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

[Features](#-implemented-features) • [Architecture](#-system-architecture) • [Calibration](#-user-configurable-ldr-threshold-calibration) • [Demonstration](#-project-demonstration) • [Screenshots](#-screenshots)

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

The system also provides a password-protected LCD and keypad interface for configuration, status monitoring, threshold calibration, and event logging.

An ESP32 acts as an IoT gateway, receiving UART telemetry from the LPC2129 and publishing the data to the HiveMQ MQTT broker. A web dashboard displays live system information.

## ✨ Implemented Features

| Feature | Description |
|---|---|
| Adaptive Lighting | Automatic brightness control using LDR sensor readings |
| RTC Scheduling | Configurable ON/OFF schedule |
| Four Lighting Zones | Independent zone-wise lighting control |
| Four Brightness Levels | 0%, 30%, 60%, and 100% |
| LDR Calibration | Three configurable ADC thresholds |
| Motion Monitoring | Zone-wise motion monitoring |
| AUTO/MANUAL Mode | Automatic and manual operation |
| LCD Interface | Real-time status and configuration display |
| Keypad Interface | Menu navigation and user configuration |
| Password Protection | Secure access to configuration menus |
| Password Change | Change the existing password |
| Fault Monitoring | Fault status and alarm indication |
| Event Logger | Fixed-size circular buffer storing up to 10 operations |
| Automatic Timeout | Automatic exit from inactive menus |
| IoT Monitoring | ESP32-based Wi-Fi and MQTT integration |
| Live Dashboard | Browser-based monitoring through MQTT |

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

### Main Controller

**LPC2129 ARM7**

Responsible for:

- Reading ADC values from the LDR sensor.
- Reading RTC time and date.
- Evaluating the lighting schedule.
- Processing motion inputs.
- Controlling four lighting zones.
- Updating LCD and keypad menus.
- Monitoring system faults.
- Sending telemetry through UART.

### IoT Gateway

**ESP32**

Responsible for:

- Receiving UART data from LPC2129.
- Connecting to Wi-Fi.
- Publishing telemetry to HiveMQ using MQTT.
- Maintaining MQTT connectivity.
- Sending data to the live web dashboard.

## ⚙️ Working Principle

1. The LPC2129 reads the ambient light intensity through the ADC.
2. The RTC provides the current time and date.
3. The scheduler checks whether the configured lighting schedule is active.
4. The firmware evaluates the ADC value against the configured thresholds.
5. Motion inputs are monitored for the four lighting zones.
6. The controller updates brightness and zone outputs.
7. LCD displays the current system status.
8. System telemetry is transmitted to the ESP32 through UART.
9. ESP32 publishes the received information to the HiveMQ MQTT broker.
10. The web dashboard displays the live system information.

## 🔄 Firmware Flowchart

```mermaid
flowchart TD
    A([Power ON]) --> B[Initialize LPC2129 Peripherals]
    B --> C[Initialize LCD, Keypad, ADC, RTC]
    C --> D[Initialize UART and Lighting Zones]
    D --> E[Read LDR ADC Value]
    E --> F[Read RTC Time and Date]
    F --> G{Schedule Active?}

    G -->|No| H[Turn OFF Scheduled Lighting]
    G -->|Yes| I[Evaluate ADC Thresholds]

    I --> J[Determine Brightness Level]
    J --> K[Check Zone Motion Inputs]
    K --> L[Update Lighting Zones]
    L --> M[Update LCD and System Status]
    M --> N[Monitor Fault and Alarm]
    N --> O[Send UART Telemetry]
    O --> P[Process Keypad Input]
    P --> Q{Configuration Requested?}

    Q -->|Yes| R[Execute Configuration Menu]
    Q -->|No| E
    R --> E
    H --> E
```

## 🖥️ Local Configuration and Status Interface

The LCD and keypad provide a local interface to interact with the streetlight controller.

The user can access configuration and monitoring options through the menu.

### Available Operations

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

The system status menu provides information about:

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

The configuration menu includes an automatic timeout mechanism.

If the user does not provide input within the configured time limit, the system exits the menu and resumes normal operation.

The LCD displays:

```text
TIME LIMIT OVER
RESUMING...
```

This allows the automatic lighting control process to continue without requiring manual menu exit.

## 🌗 User-Configurable LDR Threshold Calibration

The system uses a 10-bit ADC with a range of 0–1023.

Three configurable thresholds determine the brightness level:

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

The intended threshold order is:

```text
T100 < T60 < T30
```

The values above are example calibration values and can be changed through the configuration menu.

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

*This is an illustrative representation of the threshold decision logic. Refer to the actual firmware implementation in `brightness.c` for the exact conditions used.*

### Brightness Calibration Figure

```mermaid
flowchart TD
    A[Read ADC Value] --> B{ADC <= T100?}
    B -->|Yes| C[100% Brightness]
    B -->|No| D{ADC <= T60?}
    D -->|Yes| E[60% Brightness]
    D -->|No| F{ADC <= T30?}
    F -->|Yes| G[30% Brightness]
    F -->|No| H[0% Brightness - OFF]
```

### Calibration Workflow

1. Enter the password-protected configuration menu.
2. Select the LDR threshold calibration option.
3. Enter the required threshold values.
4. Save the updated configuration.
5. The LCD displays `CAL UPDATED`.
6. The updated threshold configuration is used by the lighting control logic.

The firmware includes EEPROM-related storage functionality. Persistence across power cycles should be verified against the actual hardware and firmware configuration.

## 🧪 Demonstrated Simulation Results

Example telemetry from the simulation:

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

Additional demonstrated menu messages include:

```text
CAL UPDATED
ON TIME SAVED
```

Example calibration observations:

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
| Keypad | Configuration and menu navigation |

## 🌐 ESP32 and MQTT Integration

The ESP32 works as an IoT communication gateway between the LPC2129 controller and the MQTT broker.

### Communication Flow

1. LPC2129 generates system telemetry.
2. UART transmits the information at 9600 baud.
3. ESP32 receives the UART data.
4. ESP32 connects to the configured Wi-Fi network.
5. ESP32 publishes the telemetry to HiveMQ.
6. The dashboard subscribes to the MQTT topic.
7. Live system information is displayed in the browser.

### MQTT Publish–Subscribe Flow

```mermaid
flowchart TD
    A[LPC2129] -->|UART 9600| B[ESP32]
    B -->|Wi-Fi| C[HiveMQ MQTT Broker]
    C -->|MQTT Publish Data| D[Web Dashboard]
    C --> E[Mobile Client]
    C --> F[Desktop Client]
```

### MQTT Configuration

| Parameter | Configuration |
|---|---|
| Microcontroller | LPC2129 |
| IoT Gateway | ESP32 |
| Communication | UART |
| UART Baud Rate | 9600 |
| Wi-Fi | ESP32 Wi-Fi |
| MQTT Broker | broker.hivemq.com |
| MQTT Port | 1883 |
| MQTT Topic | `esp32/a7a9f4/streetlight` |
| MQTT QoS | 0 |
| MQTT Library | PubSubClient |
| Dashboard | HTML / JavaScript |

The demonstration uses the public HiveMQ broker over TCP port 1883. This is suitable for a demonstration environment, not a secure production deployment.

The dashboard uses MQTT over secure WebSockets.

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
| COMPIM | Serial communication between Proteus and ESP32 |
| Virtual Terminal | UART debugging |
| I2C Debugger | I2C communication monitoring |
| Flash Magic | Microcontroller programming |
| Arduino IDE | ESP32 firmware development |
| ESP32 | Wi-Fi and MQTT gateway |
| WiFi.h | Wi-Fi connectivity |
| PubSubClient | MQTT communication |
| HiveMQ | MQTT broker |
| HTML / CSS / JavaScript | Web dashboard |
| Git / GitHub | Version control and project hosting |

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
│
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

*The tree above highlights the main project files and folders. Keil-generated dependency and intermediate files may also be present in the repository.*

## 🧩 Firmware File Information

| File | Responsibility |
|---|---|
| `main.c` | Main program entry point |
| `app.c / app.h` | Application-level logic |
| `adc.c / adc.h` | ADC configuration and reading |
| `brightness.c / brightness.h` | Brightness decision logic |
| `rtc.c / rtc.h` | RTC handling |
| `scheduler.c / scheduler.h` | Lighting schedule management |
| `motion.c / motion.h` | Motion input handling |
| `fault.c / fault.h` | Fault monitoring |
| `alarm.c / alarm.h` | Alarm handling |
| `lcd.c / lcd.h` | LCD interface |
| `kpm.c / kpm.h` | Keypad interface |
| `pwm.c / pwm.h` | PWM-related control |
| `i2c.c / i2c.h` | I2C communication |
| `eeprom.c / eeprom.h` | EEPROM communication |
| `config.c / config.h` | Configuration handling |
| `config_storage.c / config_storage.h` | Configuration storage |
| `event_logger.c / event_logger.h` | Circular buffer event logging |
| `uart_monitor.c / uart_monitor.h` | UART monitoring |
| `soft_uart.c / soft_uart.h` | Software UART functionality |
| `spi_shift.c / spi_shift.h` | Shift-register communication |
| `zone_light_spi.c / zone_light_spi.h` | Zone lighting interface |
| `ui_mannager.c / ui_mannager.h` | User-interface management |
| `date_utils.c / date_utils.h` | Date-related utilities |
| `delay.c / delay.h` | Delay functions |
| `timer.c / timer.h` | Timer functions |
| `pin_connect_block.c / pin_connect_block.h` | Pin configuration |
| `streetlight.c / streetlight.h` | Streetlight control functions |
| `led.c / led.h` | LED control functions |

## 📡 ESP32 MQTT Gateway Firmware

Location:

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

The firmware uses:

```cpp
#include <WiFi.h>
#include <PubSubClient.h>
```

Configure your own Wi-Fi credentials in the ESP32 sketch before uploading.

**Never upload personal Wi-Fi passwords or private credentials to GitHub.**

## 📄 Supporting Headers

The project uses supporting header files for peripheral definitions, configuration, and common data types.

Examples:

```text
adc_defines.h
defines.h
kpm_defines.h
lcd_defines.h
i2c_defines.h
pin_fun_defines.h
types.h
britness.h
```

## 🧰 Keil Project and Generated Files

The repository includes Keil project and linker-related files:

```text
Smart_Street_Light.uvproj
Smart_Street_Light.lnp
Smart_Street_Light.sct
Street_Light.lnp
Street_Light.sct
Startup.s
```

Keil may also generate intermediate files such as `.crf` and `.d` during compilation.

## 🚀 How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/keerthanatabjul-hub/Smart-Street-Light-RTC-LDR.git
```

### Step 2: Open the Proteus Simulation

Open:

```text
proteus_simulation/mini_project.pdsprj
```

### Step 3: Configure the LPC2129 HEX File

Select the generated firmware HEX file:

```text
Street_Light.hex
```

Configure it as the LPC2129 program file in Proteus.

### Step 4: Configure Serial Communication

- Configure the COMPIM interface.
- Select the appropriate COM port.
- Set the baud rate to 9600.
- Configure 8 data bits, no parity, and 1 stop bit (8N1).

### Step 5: Configure ESP32

Open:

```text
smart_streetlight_mqtt/smart_streetlight_mqtt.ino
```

Configure your Wi-Fi credentials and upload the sketch using Arduino IDE.

### Step 6: Start the Simulation

Start the Proteus simulation.

Ensure the ESP32 and Proteus serial communication are configured correctly.

### Step 7: Open the Live Dashboard

[🌐 Open EcoLight Maestro Live IoT Dashboard](https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC/mqtt_dashboard/ecolight.html)

Observe the live ADC values, brightness levels, zone status, and system telemetry.

## 🔄 Circular Buffer Based Event Logging

The project includes a fixed-size circular buffer for event logging.

The event logger stores up to 10 operations in a fixed-size buffer.

When the buffer becomes full, new entries overwrite the oldest entries according to the circular-buffer mechanism.

### Circular Buffer Concept

```mermaid
flowchart TD
    A[New Event] --> B[Calculate Write Position]
    B --> C[Store Event]
    C --> D[Advance Write Index]
    D --> E{Buffer Full?}
    E -->|No| F[Continue Logging]
    E -->|Yes| G[Wrap Around]
    G --> H[Overwrite Oldest Entry]
    H --> F
```

### Advantages

- Fixed memory allocation.
- Efficient event storage.
- No dynamic memory allocation required.
- Supports continuous event logging.
- Reuses memory through wrap-around indexing.

### Circular Buffer Architecture

```mermaid
flowchart LR
    A[Event 1] --> B[Event 2]
    B --> C[Event 3]
    C --> D[Event 4]
    D --> E[Event 5]
    E --> F[Event 6]
    F --> G[Event 7]
    G --> H[Event 8]
    H --> I[Event 9]
    I --> J[Event 10]
    J -->|Wrap Around| A
```

### Related Firmware Files

```text
event_logger.c
event_logger.h
ui_mannager.c
```

## 🎥 Project Demonstration

<details>
<summary><b>▶️ Click here to watch the short EcoLight Maestro project video</b></summary>

<br>

[▶️ Watch Short Project Demonstration](https://github.com/user-attachments/assets/dc815a2c-ce4e-4d2b-80aa-f868e73bf7fb)

</details>

<details>
<summary><b>▶️ Click here to watch the complete 18-minute project demonstration</b></summary>

<br>

[▶️ Watch Complete Project Demonstration on YouTube](https://youtu.be/20IpW8f-O2k)

</details>

## 📸 Screenshots

### LCD Display

![LCD Display](https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f)

### Live IoT Dashboard

#### ADC Monitoring

![Dashboard ADC](https://github.com/user-attachments/assets/a10d960f-0eda-4956-b947-1c2d21d055e9)

#### Four-Zone Brightness Monitoring

![Dashboard Zones](https://github.com/user-attachments/assets/b5dac66a-4d4a-4710-b2e7-738390e8ad52)

#### System Status

![Dashboard Status](https://github.com/user-attachments/assets/add6213d-d0d0-4940-b395-608a62545e57)

![Dashboard Status Details](https://github.com/user-attachments/assets/b80ec047-4dcb-4a6e-8456-513834057a4e)

### Mobile Dashboard

![Mobile Dashboard](https://github.com/user-attachments/assets/61332b94-6881-4190-a255-e95f2034e0c3)

### LDR Threshold Calibration

![Threshold Calibration 1](https://github.com/user-attachments/assets/d0811755-f98a-4776-9d2b-188ef1177750)

![Threshold Calibration 2](https://github.com/user-attachments/assets/a4db90a7-af34-4d83-b7a5-fc48aff8670e)

![Threshold Calibration 3](https://github.com/user-attachments/assets/f396fafe-7af1-4f3f-801b-a928b61763be)

![Threshold Calibration 4](https://github.com/user-attachments/assets/a16340ba-d9da-4ada-b58f-880a2fd34091)

![Threshold Calibration 5](https://github.com/user-attachments/assets/f74a2950-b195-405b-845e-75bcb9027d79)

### RTC Scheduling

![RTC Scheduling 1](https://github.com/user-attachments/assets/84b06161-d378-4e3f-95
