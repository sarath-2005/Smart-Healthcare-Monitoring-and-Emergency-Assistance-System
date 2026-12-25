# Smart-Healthcare-Monitoring-and-Emergency-Assistance-System
Developed a Smart Healthcare Monitoring and Emergency Assistance System using LPC2129 ARM7. Integrated LM35 and MAX30102 sensors to monitor body temperature and SpO₂ levels. Displayed health data on LCD and UART, with LED and buzzer alerts for abnormal readings.
# Smart Healthcare Monitoring and Emergency Assistance System

## 📌 Project Overview

The Smart Healthcare Monitoring and Emergency Assistance System is an embedded system developed using the LPC2129 ARM7 microcontroller to monitor patient health parameters in real time. It uses an LM35 temperature sensor and MAX30102 pulse oximeter to measure body temperature and blood oxygen saturation (SpO₂). The system displays health readings, date, and time on an LCD and UART serial monitor. LED and buzzer alerts indicate abnormal temperature and low SpO₂ levels.

## 🎯 Objectives

- Monitor patient body temperature in real time.
- Measure blood oxygen saturation (SpO₂).
- Display patient health information on an LCD.
- Maintain real-time date and time using the internal RTC.
- Generate LED and buzzer alerts during abnormal conditions.

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| LPC2129 ARM7 | Main microcontroller |
| LM35 | Body temperature measurement |
| MAX30102 | SpO₂ measurement |
| 16×2 LCD | Display health parameters |
| LED | Visual alert |
| Buzzer | Audio alert |
| UART | Serial communication |

## 💻 Software and Technologies

- Embedded C
- Keil µVision IDE
- Proteus (initial development and testing)
- ARM7 LPC2129
- ADC
- I2C Communication
- UART Communication
- Internal RTC

## ⚙️ Working Principle

1. The LPC2129 microcontroller initializes the ADC, LCD, UART, I2C, and RTC peripherals.
2. The LM35 sensor measures body temperature, and the ADC converts analog signals into digital values.
3. The MAX30102 sensor collects red and infrared signals to calculate SpO₂ levels through I2C communication.
4. Temperature, SpO₂, date, and time are displayed on the LCD and UART serial monitor.
5. If the temperature exceeds 38°C or SpO₂ falls below 85%, the system generates alerts using an LED and buzzer.

## 📂 Project Structure

```text
Smart-Healthcare-Monitoring-System/
│
├── header.h
├── main.c
├── adc.c
├── lcd.c
├── i2c.c
├── max30102.c
├── rtc_driver.c
├── temp_driver.c
├── delay_driver.c
└── uart_driver.c
```

## 🚀 Key Features

- Real-time body temperature monitoring.
- SpO₂ measurement using MAX30102.
- LCD-based patient health monitoring.
- RTC-based date and time display.
- UART serial monitoring.
- Automatic LED and buzzer alerts.
- Modular embedded C programming.

## 📈 Applications

- Basic patient health monitoring.
- Healthcare monitoring prototypes.
- Embedded systems learning and development.
- Medical electronics projects.

## 👨‍💻 Project Domain

**Embedded Systems | ARM7 | Embedded C | Healthcare Electronics**
