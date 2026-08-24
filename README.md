# 🚨 Detecting Deauthentication Using NodeMCU ESP8266

<p align="center">
  <b>A Low-Cost Wireless Intrusion Detection System for Real-Time Wi-Fi Deauthentication Detection</b>
</p>

<p align="center">
  <img src="screenshots/project-poster.png" alt="Project Poster" width="850">
</p>

<p align="center">
  <a href="#-project-overview">Overview</a> •
  <a href="#-features">Features</a> •
  <a href="#-how-it-works">How It Works</a> •
  <a href="#-hardware-requirements">Hardware</a> •
  <a href="#-installation--setup">Setup</a> •
  <a href="#-testing">Testing</a>
</p>

---

## 📌 Project Overview

**Detecting Deauthentication Using NodeMCU ESP8266** is a low-cost, hardware-based wireless intrusion detection project designed to monitor nearby Wi-Fi traffic and identify **IEEE 802.11 deauthentication frames**.

The NodeMCU ESP8266 operates in **promiscuous mode**, allowing it to passively monitor wireless packets without connecting to a specific Wi-Fi network. Captured packets are inspected in real time, and when a deauthentication frame is detected, the system immediately activates a visual and audible alert.

### 🚨 When a deauthentication frame is detected:

* 🔴 **LED turns ON**
* 🔊 **Buzzer is activated**
* 📡 **ESP8266 continues monitoring Wi-Fi traffic**
* 🔄 **Channel hopping scans channels 1–13**

> ⚠️ This project is intended for cybersecurity education, research, defensive monitoring, and authorized testing environments.

---

# 🎯 Project Objectives

* Detect Wi-Fi deauthentication frames in real time
* Monitor IEEE 802.11 wireless traffic
* Use ESP8266 promiscuous mode for passive packet monitoring
* Identify the `0xC0` deauthentication frame value
* Alert the user using an LED and buzzer
* Demonstrate low-cost wireless intrusion detection
* Promote cybersecurity awareness and Wi-Fi security research

---

# 🏗️ System Architecture

<p align="center">
  <img src="screenshots/system-architecture.png" alt="System Architecture" width="1000">
</p>

```text
Normal / Suspicious Wi-Fi Traffic
              │
              ▼
     ┌───────────────────┐
     │  NodeMCU ESP8266  │
     │ Promiscuous Mode  │
     └─────────┬─────────┘
               │
               ▼
     ┌───────────────────┐
     │  Packet Analysis  │
     │                   │
     │ Check for 0xC0    │
     │ Deauth Frame      │
     └─────────┬─────────┘
               │
               ▼
       ┌───────────────┐
       │ Attack Frame? │
       └───────┬───────┘
           No  │  Yes
               │
       Continue Monitoring
                   │
                   ▼
          ┌────────────────┐
          │ 🚨 ALERT SYSTEM │
          ├────────────────┤
          │ 🔴 LED ON       │
          │ 🔊 Buzzer ON    │
          └────────────────┘
```

---

# ⚙️ How It Works

## 1. ESP8266 Initialization

The NodeMCU ESP8266 is configured for Wi-Fi monitoring.

```cpp
wifi_set_opmode(STATION_MODE);
WiFi.disconnect();
```

## 2. Promiscuous Mode

The ESP8266 is configured to receive nearby Wi-Fi traffic.

```cpp
wifi_set_promiscuous_rx_cb(sniffer);
wifi_promiscuous_enable(1);
```

## 3. Packet Detection

Incoming packets are passed to the packet-sniffing function.

The system checks for:

```text
0xC0 → Deauthentication Frame
```

When a matching frame is detected:

```cpp
if (buf[12] == 0xC0) {
    deauthCooldown = millis();
}
```

## 4. Alert Activation

When recent deauthentication activity is detected:

```text
🔴 LED     → ON
🔊 Buzzer  → ON
```

After the configured cooldown period without new detection:

```text
LED     → OFF
Buzzer  → OFF
```

## 5. Channel Hopping

The ESP8266 automatically changes channels to increase monitoring coverage:

```text
Channel 1 → 2 → 3 → ... → 13 → 1
```

---

# ✨ Features

| Feature               | Description                            |
| --------------------- | -------------------------------------- |
| 📡 Passive Monitoring | Monitors nearby Wi-Fi traffic          |
| 👁️ Promiscuous Mode  | Receives surrounding wireless packets  |
| 🚨 Deauth Detection   | Detects `0xC0` deauthentication frames |
| 🔴 LED Alert          | Visual attack indication               |
| 🔊 Buzzer Alert       | Audible warning                        |
| 🔄 Channel Hopping    | Monitors Wi-Fi channels 1–13           |
| ⚡ Real-Time Detection | Immediate response to detected frames  |
| 💰 Low Cost           | Built with inexpensive components      |
| 🎓 Educational        | Suitable for cybersecurity learning    |

---

# 🧰 Hardware Requirements

| Component       |    Quantity |
| --------------- | ----------: |
| NodeMCU ESP8266 |           1 |
| Breadboard      |           1 |
| LED             |           1 |
| 220Ω Resistor   |           1 |
| Buzzer          |           1 |
| Jumper Wires    | As required |
| USB Cable       |           1 |

### 💰 Approximate Cost

| Component                    | Approximate Cost (PKR) |
| ---------------------------- | ---------------------: |
| ESP8266                      |                    950 |
| Breadboard                   |                    300 |
| USB Cable                    |                    200 |
| Buzzer                       |                     70 |
| Jumper Wires, LED & Resistor |                     50 |
| **Total**                    |          **1,570 PKR** |

---

# 🔌 Pin Configuration

| Component               | ESP8266 Pin |
| ----------------------- | ----------- |
| 🔴 Deauthentication LED | `D5`        |
| 🔊 Buzzer               | `D6`        |

> Make sure that all hardware components share a common ground connection.

---

# 📸 Hardware Prototype

<p align="center">
  <img src="screenshots/hardware-prototype.jpg" alt="ESP8266 Hardware Prototype" width="850">
</p>

The prototype uses a NodeMCU ESP8266 connected to an external LED and buzzer on a breadboard.

---

# 📂 Project Structure

```text
Detecting-Deauthentication-Using-NodeMCU-ESP8266/
│
├── src/
│   └── Deauth_Detector.ino
│
├── screenshots/
│   ├── system-architecture.png
│   ├── project-poster.png
│   ├── hardware-prototype.jpg
│   └── cyberguard-expo.png
│
├── docs/
│   ├── Project-Report.pdf
│   └── Final-Poster.pdf
│
├── README.md
├── LICENSE
└── .gitignore
```

---

# 💻 Software Requirements

* Arduino IDE
* ESP8266 Board Package
* ESP8266WiFi Library
* NodeMCU USB Driver

---

# 🚀 Installation & Setup

### 1️⃣ Install Arduino IDE

Install the Arduino IDE on your computer.

### 2️⃣ Install ESP8266 Board Support

Open:

```text
Tools → Board → Boards Manager
```

Search for:

```text
ESP8266
```

Install the ESP8266 board package.

### 3️⃣ Connect the NodeMCU

Connect your NodeMCU ESP8266 to the computer using a USB cable.

### 4️⃣ Select the Board

In Arduino IDE:

```text
Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)
```

### 5️⃣ Open the Project

Open:

```text
src/Deauth_Detector.ino
```

### 6️⃣ Upload the Code

Click the **Upload** button.

### 7️⃣ Start Monitoring

The device will:

```text
📡 Monitor Wi-Fi traffic
🔄 Hop between channels
🔍 Inspect received packets
🚨 Activate LED and buzzer when deauthentication activity is detected
```

---

# 🧪 Testing

The project was tested in a controlled Wi-Fi environment.

## 🟢 Normal Network Activity

```text
Wi-Fi Traffic       → Normal
Deauth Detection    → No
LED                 → OFF
Buzzer              → OFF
```

## 🔴 Deauthentication Activity Detected

```text
Wi-Fi Traffic       → Suspicious Management Frame
Detected Value      → 0xC0
LED                 → ON 🔴
Buzzer              → ON 🔊
```

---

# 🏆 Project Exhibition

This project was presented at:

## CyberGuard 2025: CPS Security Expo

📅 **30 December 2025**
📍 **Faculty of Engineering**
🏛️ **The Islamia University of Bahawalpur, Pakistan**

<p align="center">
  <img src="screenshots/cyberguard-expo.png" alt="CyberGuard 2025 Expo" width="850">
</p>

---

# ⚠️ Limitations

* The system detects suspicious frames but does not block attacks
* Channel hopping may miss very short events
* ESP8266 has hardware and processing limitations
* The detector does not identify the physical location of a source
* The project is intended primarily for educational and basic monitoring purposes

---

# 🔮 Future Improvements

* [ ] OLED display for real-time monitoring
* [ ] Web-based dashboard
* [ ] Mobile notifications
* [ ] Email alerts
* [ ] Event logging with timestamps
* [ ] Packet-rate threshold analysis
* [ ] Improved detection logic
* [ ] Support for additional wireless management frames
* [ ] ESP32 implementation
* [ ] Machine-learning-based traffic classification
* [ ] Integration into a larger wireless intrusion detection system

---

# 👥 Project Team

* **Shan Rasool**
* **Ahmad Ghaffari**
* **Muhammad Affan**
* **Faizan Manazir**

## 👨‍🏫 Supervisor

**Dr. Iftikhar Rasheed**

---

# 🎓 Academic Information

**BS Cyber Security and Digital Forensics**
**Department of Information and Communication Engineering**
**The Islamia University of Bahawalpur**

---

# ⚖️ Ethical Use Disclaimer

This project is intended strictly for:

* Cybersecurity education
* Academic research
* Wireless security awareness
* Defensive monitoring
* Authorized laboratory testing

Do not use this project to interfere with, disrupt, or access wireless networks without explicit authorization.

---

# ⭐ Support

If you find this project useful:

* ⭐ Star the repository
* 🍴 Fork the project
* 🐛 Report issues
* 💡 Suggest improvements

---

<p align="center">
  <b>🔐 Building low-cost solutions for cybersecurity education and wireless security awareness.</b>
</p>

<p align="center">
  Made with ❤️ for Cybersecurity & Embedded Systems
</p>
