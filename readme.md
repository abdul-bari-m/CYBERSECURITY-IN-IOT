
# CYBERSECURITY IN IOT

---

## Introduction

This project explores how ESP32 can be used to monitor nearby WiFi traffic using promiscuous mode. Instead of connecting to a WiFi network, the ESP32 listens to all nearby WiFi packets and analyzes them.

The goal of this project is to detect repeated packet activity from the same device within a short time window and trigger an alert when a threshold is reached.

This project helped me understand how wireless communication works at a lower level.

---

## What This Project Does

* Enables ESP32 WiFi promiscuous mode
* Captures nearby WiFi packets
* Extracts source MAC addresses
* Counts packet attempts from each device
* Detects repeated attempts within a time window
* Triggers an alert (LED) when threshold is exceeded
* Displays packet activity in Serial Monitor

---

## How It Works

1. ESP32 is set to Station Mode.
2. Promiscuous mode is enabled.
3. Every WiFi packet received triggers a callback function.
4. The source MAC address is extracted.
5. The system tracks:

   * First detection time
   * Number of attempts within 10 seconds
6. If a device sends more than 5 packets within 10 seconds:

   * An iteration is detected
   * LED turns on briefly as an alert

Additionally, the system prints total packets detected every 10 seconds.

---

## Example Output

![WiFi Sniffer Output](sniffer_output.png)

The screenshot above shows:

* Detected MAC addresses
* Attempt counts
* Iteration detection messages
* Total packet count within time window

This confirms that the ESP32 is actively monitoring nearby WiFi traffic.

---

## Components Used

* ESP32 (Wrover / Dev Module)
* Built-in WiFi hardware
* On-board LED (GPIO 2)
* Arduino IDE

---

## What I Learned

Through this project, I learned:

* How WiFi packets are structured
* How to enable promiscuous mode in ESP32
* How callback functions work in embedded systems
* How to track devices using MAC addresses
* How time-based logic works using millis()

This project helped me understand the internal behavior of wireless communication instead of just connecting to WiFi normally.

---

## Conclusion

This project demonstrates how ESP32 can be used for low-level WiFi monitoring and basic packet analysis.

It gave me deeper insight into wireless communication and device activity detection.

---

## Author

**Name:** Your Name Here
**Project:** WiFi Packet Monitoring & Iteration Detection
**Platform:** ESP32

---
