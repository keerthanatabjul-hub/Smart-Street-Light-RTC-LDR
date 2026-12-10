<div align="center">💡 EcoLight Maestro

RTC-Based Adaptive Smart Street Lighting System with IoT Monitoring

Smart lighting • Adaptive control • Live IoT telemetry

"ARM7" (https://img.shields.io/badge/ARM7-LPC2129-2563EB?style=for-the-badge)
"Embedded C" (https://img.shields.io/badge/Embedded-C-00599C?style=for-the-badge&logo=c)
"ESP32" (https://img.shields.io/badge/ESP32-WiFi-E7352C?style=for-the-badge&logo=espressif)
"MQTT" (https://img.shields.io/badge/MQTT-HiveMQ-660066?style=for-the-badge)
"Proteus" (https://img.shields.io/badge/Simulation-Proteus-16A34A?style=for-the-badge)
"Keil" (https://img.shields.io/badge/IDE-Keil%20uVision-F59E0B?style=for-the-badge)

4 lighting zones · 3 configurable thresholds · 4 brightness levels

"Features" (#-implemented-features) • "Architecture" (#-system-architecture) • "Calibration" (#-user-configurable-ldr-threshold-calibration) • "Demonstration" (#-project-demonstration) • "Screenshots" (#-screenshots)

</div>---

📖 Project Overview

EcoLight Maestro is an embedded street lighting prototype designed to reduce unnecessary lighting by combining RTC-based scheduling, ambient light measurement, adaptive brightness and zone-wise motion detection.

A password-protected LCD and keypad interface enables local configuration. An ESP32 gateway extends the LPC2129 Proteus simulation to live mobile and laptop monitoring through HiveMQ MQTT.

✨ Implemented Features

Feature| Description
RTC scheduling| Configurable ON and OFF times, date and time management
Automatic mode| Lighting decisions based on schedule and ambient light
Manual mode| Local manual lighting operation
Adaptive brightness| 0%, 30%, 60% and 100% brightness levels
Threshold editing| Configurable ADC thresholds T100, T60 and T30
Four-zone lighting| Individual brightness status for Z1–Z4
Motion detection| Zone-wise motion monitoring and adaptive lighting
Password protection| Password-based access to configuration menus
Change password| Local password modification through keypad
Status display (STS)| View operating status, faults, motion and lighting schedule
Fault monitoring| Fault status and alarm indication
Menu exit| Option 8 exits the applicable configuration menu
IoT monitoring| UART-to-MQTT telemetry via ESP32 and HiveMQ
Circular buffer event logging| Stores the 10 most recent system events with automatic overwrite of the oldest record
Automatic menu timeout| Exits the configuration interface and resumes normal lighting operation

🏗️ System Architecture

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

⚙️ Working Principle

1. Read ambient light through the LDR and ADC.
2. Read RTC date and time and evaluate the configured lighting schedule.
3. Determine brightness according to operating mode, thresholds and motion inputs.
4. Update the four lighting zones and LCD status.
5. Monitor fault and alarm conditions.
6. Allow authorized users to edit configuration through the keypad.
7. Transmit status lines through UART to the ESP32 gateway for MQTT publishing.

Firmware Flowchart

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

🔐 Local Configuration and Status Interface

Function| Purpose
Password entry| Restrict access to settings
Password change| Update local access password
RTC editing| Set hour, minute, second, day, date, month and year
ON time| Configure street light activation time
OFF time| Configure street light deactivation time
Threshold setting| Edit ADC brightness thresholds
STS display| Inspect brightness, motion, faults and schedule
Exit (8)| Leave the applicable menu

📊 System Status Monitoring

The STS operation provides real-time system status through the keypad-based LCD interface.

The following parameters can be monitored:

- Zone Brightness Monitoring: Displays the individual brightness levels of all four zones (Z1, Z2, Z3 and Z4).
- Lighting Schedule Monitoring: Displays the configured ON and OFF times.
- Fault Status Monitoring: Displays the current system fault condition.
- Motion Status Monitoring: Displays whether motion is detected or not.

This feature provides local system diagnostics without requiring an external MQTT dashboard.

⏳ Automatic Menu Timeout and System Resumption

- Automatically exits the configuration interface when the permitted time limit expires.
- Displays "TIME LIMIT OVER" and "RESUMING..." on the LCD.
- Returns the system to normal street lighting operation.
- Prevents the system from remaining indefinitely in the configuration interface.

🎚️ User-Configurable LDR Threshold Calibration

The LPC2129 reads the LDR using its 10-bit ADC (0–1023). The system uses three independently configurable thresholds: T100, T60 and T30 to determine four brightness levels during the active lighting schedule in AUTO mode.

Configurable Threshold Values

Threshold| Demonstrated setting| Input range
T100| 300| 0–1023
T60| 600| 0–1023
T30| 850| 0–1023

ADC-Based Brightness Decision Logic

The firmware evaluates the ADC reading against the three threshold values. For the intermediate brightness levels, two threshold conditions are checked together to identify the corresponding ADC range.

ADC condition| Threshold comparison| Base brightness
ADC ≤ T100| Below or equal to T100| 100%
T100 < ADC ≤ T60| Between T100 and T60| 60%
T60 < ADC ≤ T30| Between T60 and T30| 30%
ADC > T30| Above T30| 0% (OFF)

Illustrative C logic for the threshold-range operation:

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

Here, the 60% condition checks both T100 and T60, while the 30% condition checks both T60 and T30. This identifies the ADC range between the two thresholds.

Therefore, the project uses three configurable thresholds and four brightness states.

Exact equality handling at threshold boundaries depends on the firmware comparisons. Motion and fault logic may affect the final zone outputs. The intended calibration order is T100 < T60 < T30; enforcement of this order has not been verified in source code.

Brightness Calibration Figure

flowchart TD
    A[Read LDR ADC Value] --> B{ADC <= T100?}
    B -->|Yes| C[100% Brightness]
    B -->|No| D{ADC <= T60?}
    D -->|Yes| E[60% Brightness]
    D -->|No| F{ADC <= T30?}
    F -->|Yes| G[30% Brightness]
    F -->|No| H[0% - OFF]

Calibration Workflow

1. Enter the password-protected configuration menu using the keypad.
2. Select threshold calibration and view the existing values ("OLD T100:300", "T60:600 T30:850").
3. Enter T100, T60 and T30 individually using the LCD prompts and matrix keypad.
4. Observe "CAL UPDATED" after the calibration operation.
5. Return to normal operation and monitor ADC readings and brightness through STS, UART and MQTT.

This allows calibration without rebuilding the firmware. The Proteus I2C debugger shows EEPROM-bus transactions; persistence after a power cycle has not been independently verified.

Demonstrated Simulation Results

Test| Observed result
ADC = 341| Display brightness 60%
ADC = 682| Display brightness 30%
Threshold configuration| LCD displays "CAL UPDATED"
ON-time configuration| LCD displays "ON TIME SAVED"
Active schedule| ON 18:00, OFF 06:00, AUTO mode
Motion status| Z1=0, Z2=0, Z3=0, Z4=0
Fault and alarm status| NO FAULT, IDLE

The 682 ADC test is shown in the Proteus virtual terminal at simulated time 18:02:40 on 16/05/2026. These are prototype simulation observations, not measured field performance.

🧠 LPC2129 Peripherals and Interfaces

Peripheral / interface| Application
GPIO| LED, keypad, LCD and digital input interfacing
ADC| LDR ambient light measurement
RTC| Date, time and lighting schedule
PWM / timers| Brightness control and timing
External interrupt (EINT0)| Menu activation and user interaction
UART| Serial telemetry to the ESP32 gateway
SPI / serial shift register| LED output expansion
I2C / EEPROM| Configuration storage interface

📡 ESP32 and MQTT Integration

The ESP32 receives newline-delimited UART data at 9600 baud, trims whitespace, ignores empty messages and publishes each valid line to HiveMQ. The MQTT client checks connectivity and retries MQTT connections when disconnected.

Parameter| Configuration
Wi-Fi mode| Station (WIFI_STA)
MQTT library| PubSubClient
Broker| broker.hivemq.com
TCP port| 1883 (unencrypted demonstration)
Topic| "esp32/a7a9f4/streetlight"
Publish QoS| 0
Client ID| MAC-derived identifier
MQTT packet buffer| 1024 bytes

MQTT Publish–Subscribe Flow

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

Example Telemetry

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

The values above are example telemetry, not fixed operating settings. Mobile and laptop clients subscribe to the same topic using distinct client IDs. The custom HTML dashboard provides live IoT monitoring through MQTT over secure WebSockets and supports desktop and mobile browsers.

🛠️ Tools and Technologies

Tool / technology| Purpose
Keil µVision| LPC2129 firmware development
Embedded C| ARM7 application and peripheral programming
Proteus| Circuit simulation and serial integration
COMPIM| Simulation-to-COM-port serial bridge
Virtual Terminal| Serial debugging in Proteus
I2C Debugger| Inspect I2C bus transactions in Proteus
Flash Magic| Physical LPC2129 programming tool
Arduino IDE / C++| ESP32 gateway development
WiFi.h / PubSubClient.h| Network and MQTT communication
HiveMQ| MQTT broker and remote monitoring
Git / GitHub| Version control and project hosting

📂 Project Structure

The repository uses a flat root layout. The following inventory combines the existing README and supplied repository screenshots.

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

Firmware File Information

Click a filename to open its source in this repository. Module descriptions are based on filenames and the documented architecture; individual implementations have not been inspected.

Source file| Header file| Purpose
"main.c" (main.c)| —| Program entry point
"app.c" (app.c)| "app.h" (app.h)| Application coordination
"streetlight.c" (streetlight.c)| "streetlight.h" (streetlight.h)| Street lighting control
"brightness.c" (brightness.c)| "brightness.h" (brightness.h)| Brightness decision logic
"scheduler.c" (scheduler.c)| "scheduler.h" (scheduler.h)| Lighting schedule logic
"motion.c" (motion.c)| "motion.h" (motion.h)| Motion input handling
"fault.c" (fault.c)| "fault.h" (fault.h)| Fault handling
"alarm.c" (alarm.c)| "alarm.h" (alarm.h)| Alarm handling
"config.c" (config.c)| "config.h" (config.h)| User configuration
"config_storage.c" (config_storage.c)| "config_storage.h" (config_storage.h)| Configuration storage
"event_logger.c" (event_logger.c)| "event_logger.h" (event_logger.h)| Event logging
"date_utils.c" (date_utils.c)| "date_utils.h" (date_utils.h)| Date utilities
"adc.c" (adc.c)| "adc.h" (adc.h)| ADC interface
"delay.c" (delay.c)| "delay.h" (delay.h)| Delay utilities
"eint.c" (eint.c)| "eint.h" (eint.h)| External interrupt interface
"i2c.c" (i2c.c)| "i2c.h" (i2c.h)| I2C communication
"eeprom.c" (eeprom.c)| "eeprom.h" (eeprom.h)| EEPROM interface
"kpm.c" (kpm.c)| "kpm.h" (kpm.h)| Matrix keypad interface
"lcd.c" (lcd.c)| "lcd.h" (lcd.h)| LCD interface
"led.c" (led.c)| "led.h" (led.h)| LED interface
"pin_connect_block.c" (pin_connect_block.c)| "pin_connect_block.h" (pin_connect_block.h)| Pin function configuration
"pwm.c" (pwm.c)| "pwm.h" (pwm.h)| PWM interface
"rtc.c" (rtc.c)| "rtc.h" (rtc.h)| Real-time clock interface
"timer.c" (timer.c)| "timer.h" (timer.h)| Timer interface
"soft_uart.c" (soft_uart.c)| "soft_uart.h" (soft_uart.h)| Software UART interface
"uart_monitor.c" (uart_monitor.c)| "uart_monitor.h" (uart_monitor.h)| UART status monitoring
"spi_shift.c" (spi_shift.c)| "spi_shift.h" (spi_shift.h)| SPI shift-register interface
"zone_light_spi.c" (zone_light_spi.c)| "zone_light_spi.h" (zone_light_spi.h)| SPI zone lighting interface
"ui_mannager.c" (ui_mannager.c)| "ui_mannager.h" (ui_mannager.h)| User interface management

📡 ESP32 MQTT Gateway Firmware

The ESP32 acts as an IoT gateway between the LPC2129 microcontroller and the HiveMQ MQTT broker.

- UART-based telemetry reception
- Wi-Fi connectivity
- MQTT data publishing
- Desktop and mobile remote monitoring

Source Code:

"ESP32 MQTT Gateway Firmware" (smart_streetlight_mqtt/smart_streetlight_mqtt.ino)

Supporting Headers

File| Purpose
"adc_defines.h" (adc_defines.h)| ADC definitions
"defines.h" (defines.h)| Shared definitions
"kpm_defines.h" (kpm_defines.h)| Keypad definitions
"lcd_defines.h" (lcd_defines.h)| LCD definitions
"i2c_defines.h" (i2c_defines.h)| I2C definitions
"pin_fun_defines.h" (pin_fun_defines.h)| Pin function definitions
"types.h" (types.h)| Shared data types
"britness.h" (britness.h)| Brightness-related header (filename as shown)

Keil Project and Generated Files

File / extension| Purpose
".gitignore"| Git exclusion rules
"Smart_Street_Light.uvproj"| Keil project configuration
"Startup.s"| ARM startup assembly
"Smart_Street_Light.sct", "Street_Light.sct"| Linker scatter configuration
"Smart_Street_Light.lnp", "Street_Light.lnp"| Linker input files
"Smart_Street_Light_Target 1.dep"| Build dependency information
"*.crf"| Compiler cross-reference output
"*.d" (including "faulty.d" and "startup.d")| Generated dependency files

The repository includes the ESP32 MQTT gateway firmware, Proteus simulation project, compiled HEX file and web-based MQTT dashboard.

▶️ How to Run

1. Download or clone this repository.
2. Open "proteus_simulation/mini_project.pdsprj" in Proteus.
3. Select "Street_Light.hex" as the microcontroller Program File.
4. Connect the ESP32 to the laptop through USB.
5. Configure COMPIM with the ESP32 COM port and 9600 baud, 8N1 settings.
6. Upload the ESP32 MQTT gateway sketch with your own Wi-Fi credentials if not already programmed.
7. Close Arduino Serial Monitor.
8. Start the Proteus simulation.
9. Open the "Live IoT Dashboard" (https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC-LDR/mqtt_dashboard/ecolight.html).
10. Observe real-time ADC, brightness, motion, RTC and fault status.

🔄 Circular Buffer Based Event Logging

The EcoLight Maestro firmware includes a circular buffer mechanism for event logging, accessible through Operation 6 of the local configuration menu.

Circular Buffer Concept

A circular buffer is a fixed-size data structure in which the index wraps back to the beginning after reaching the last available position.

It enables efficient memory utilization in embedded systems without requiring continuous dynamic memory allocation.

Advantages

- Fixed memory utilization.
- Efficient event storage and retrieval.
- Suitable for resource-constrained microcontrollers.
- Useful for system monitoring and firmware debugging.

Circular Buffer Architecture

flowchart LR
    A[System Events] --> B[Event Logger]
    B --> C[Circular Buffer]
    C --> D[Operation 6]
    D --> E[Event Access]

Related Firmware Files

File| Purpose
"event_logger.c" (event_logger.c)| Event logging implementation
"event_logger.h" (event_logger.h)| Event logging declarations
"ui_mannager.c" (ui_mannager.c)| User menu interface

🎥 Project Demonstration

📱 Short Project Demonstration

<details>
<summary><b>▶️ Click here to watch the short EcoLight Maestro project video</b></summary><br>"▶️ Watch Short Project Demonstration" (https://github.com/user-attachments/assets/dc815a2c-ce4e-4d2b-80aa-f868e73bf7fb)

</details>🎬 Complete 18-Minute Project Demonstration

<details>
<summary><b>▶️ Click here to watch the complete project demonstration</b></summary><br>Watch the complete 18-minute EcoLight Maestro project demonstration:

"▶️ Watch Full Project Demonstration on YouTube" (https://youtu.be/20IpW8f-O2k)

Demonstration Covers

- Proteus circuit simulation
- LPC2129 ARM7 controller
- Automatic street-light brightness control
- RTC-based scheduling
- Four-zone lighting operation
- LDR threshold calibration
- LCD and keypad configuration
- ESP32 and HiveMQ MQTT integration
- Live IoT dashboard monitoring

</details>📸 Screenshots

Expand a category to view screenshots. Click a linked name or image to open the full-size image.

<details>
<summary><b>📁 Real-Time LCD Display</b></summary><br>Screenshot| Preview
Normal Operating Mode – RTC and Brightness Display| <img width="700" alt="Normal Operating Mode – RTC and Brightness Display" src="https://github.com/user-attachments/assets/6d65d8a5-a03b-4631-8d81-bf289c82f63f" />

</details>🌐 Live IoT Dashboard

"🚀 Launch EcoLight Maestro Live Dashboard" (https://keerthanatabjul-hub.github.io/Smart-Street-Light-RTC-LDR/mqtt_dashboard/ecolight.html)

The dashboard provides real-time monitoring of:

- LDR ADC values and ADC history
- Zone-wise street light brightness
- Motion detection
- AUTO/MANUAL operating mode
- RTC-based scheduling
- Fault detection and alarm status

Dashboard Source: "ecolight.html" (mqtt_dashboard/ecolight.html)

«Note: Live telemetry is available when the Proteus simulation and ESP32 MQTT gateway are running.»

<details>
<summary><b>📁 Desktop MQTT Dashboard</b></summary><br>Screenshot| Preview
ADC History| <img width="700" alt="ADC History" src="https://github.com/user-attachments/assets/a10d960f-0eda-4956-b947-1c2d21d055e9" />
Zone Brightness| <img width="700" alt="Zone Brightness" src="https://github.com
