# VR-IoT Integration: Gesture-Controlled Smart Lighting

Bridging virtual environments with physical-world control. This project features an interactive Virtual Reality (VR) scene where hand gestures control real-world physical lights in real-time, using an ESP32/NodeMCU microcontroller and custom firmware.

## 🚀 Project Overview

This project is a seamless integration of immersive Virtual Reality and physical Internet of Things (IoT) hardware. By mapping hand-tracking gesture data in a virtual environment to real-world triggers, we enable physical light control directly from a VR space.

- **Immersive Control:** Virtual locomotion and object manipulation trigger real-world hardware.
- **Gesture Mapping:** Left and right-hand gestures map to OSC parameters (e.g., controlling light intensity, color cycling, and volumetric fog density).
- **ESP32 Controller:** An ESP32 Dev Board runs an HTTP web server that serves as the controller interface for the physical lights.

---

## 🛠️ Tech Stack

### Virtual Reality (VR)
- **Engine:** Unreal Engine 5.6
- **Protocol:** OSC (Open Sound Control) for real-time gesture data streaming
- **Features:** Hand-gesture tracking, volumetric fog system, dynamic light colors synced to beat

### Internet of Things (IoT)
- **Microcontroller:** ESP32 / NodeMCU
- **Language:** C++ (Arduino IDE framework)
- **API Protocol:** RESTful API endpoints (`/led/on`, `/led/off`, `/led/toggle`) returning JSON payloads

---

## 📂 Repository Structure

```text
├── node_mcu_firmware/
│   └── node_mcu_firmware.ino  # ESP32 C++ firmware & local web controller
├── .gitignore                 # Excludes build artifacts and temp files
└── README.md                  # Project documentation
```

---

## 🔌 Setup & Installation

### 1. Firmware Setup (ESP32)
1. Open `node_mcu_firmware/node_mcu_firmware.ino` in the Arduino IDE.
2. Install the ESP32 board support packages in Arduino IDE.
3. Update the Wi-Fi credentials:
   ```cpp
   const char* ssid     = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. Select your ESP32 board and upload the code.
5. Open the Serial Monitor (115200 baud) to view the local IP address assigned to the ESP32.

### 2. Integration with VR Scene
- Configure the OSC transmitter in your Unreal Engine project to target the ESP32's IP address.
- Send GET requests to `http://<ESP32_IP>/led/toggle` (or `/led/on` / `/led/off`) when VR gesture triggers are activated.

---

## 👥 Credits & Collaboration

This project was built collaboratively:
- **Maithili Vyas** — System Integration, Architecture Design, and Presentation.
- **Jagdish** — IoT Firmware Development and Hardware Assembly.
- **Gyanendra** — VR Environment Development and Hand-Gesture OSC Mapping in Unreal Engine.
