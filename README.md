# IoT Smart Room Control System

## 📋 Project Overview

This project implements an IoT-based smart room control system using ESP8266 microcontroller. The system allows remote monitoring and control of various room components such as lights, fans, temperature, and security systems through the Blynk platform.

## 🛠️ Technologies Used

- **Microcontroller**: ESP8266 (NodeMCU)
- **IoT Platform**: Blynk (both Android and Web applications)
- **Programming Language**: Arduino C++
- **Communication Protocol**: Wi-Fi
- **Sensors**: Temperature, motion, light sensors (as applicable)
- **Actuators**: Relays, servo motors, LEDs

## 📦 Components Used

- ESP8266 NodeMCU module
- Relay modules for switching appliances
- Temperature sensor (DHT11/DHT22)
- PIR motion sensor
- Light sensor
- LEDs for indication
- Connecting wires and breadboard
- Power supply

## 🔧 Setup Instructions

1. Install the Arduino IDE
2. Add ESP8266 board support in Arduino IDE
3. Install required libraries:
   - Blynk library
   - DHT sensor library (if using DHT sensors)
   - Other relevant libraries
4. Download the IoT_SmartRoom_ESP8266.ino file
5. Upload the code to your ESP8266 board
6. Install the Blynk app on your smartphone
7. Create a new project in Blynk and configure the pins according to the code
8. Use the authentication token provided by Blynk in the code

## ⚙️ Configuration

Before uploading the code:
1. Replace `YourAuthToken` with the actual authentication token from the Blynk app
2. Update Wi-Fi credentials (SSID and password) in the code
3. Adjust pin assignments according to your hardware connections

## 📷 Project Images

<table>
  <tr>
    <!-- Left column: Vertical image -->
    <td>
      <img src="https://github.com/MohammadSoroushRabiei/IoT_SmartRoom_ESP8266/blob/main/Android%20Blynk%20Platform%20Screenshot.jpg" 
           alt="Android Blynk" width="250"/>
    </td>
    <!-- Right column: Two horizontal images stacked -->
    <td>
      <img src="https://github.com/MohammadSoroushRabiei/IoT_SmartRoom_ESP8266/blob/main/Web%20Blynk%20Platform%20Screenshot.png" 
           alt="Web Blynk" width="400"/><br>
      <img src="https://github.com/MohammadSoroushRabiei/IoT_SmartRoom_ESP8266/blob/main/Screenshot%202025-07-04%20185018.png" 
           alt="Circuit" width="400"/>
    </td>
  </tr>
</table>

---

## 🎥 Demo Videos

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/MohammadSoroushRabiei/IoT_SmartRoom_ESP8266/blob/main/01.mp4">
        <img src="https://img.shields.io/badge/Video-01-blue?style=for-the-badge" alt="Video 1"/>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/MohammadSoroushRabiei/IoT_SmartRoom_ESP8266/blob/main/02.mp4">
        <img src="https://img.shields.io/badge/Video-02-green?style=for-the-badge" alt="Video 2"/>
      </a>
    </td>
  </tr>
</table>

---

## 📊 Features

- Remote control of room appliances via smartphone
- Real-time monitoring of room temperature
- Motion detection and alert system
- Web-based control interface
- Energy-efficient operation
- Easy to expand with additional sensors and actuators

## 🚀 Usage

1. Power on the ESP8266 module
2. Wait for successful Wi-Fi connection
3. Open the Blynk app on your smartphone
4. Use the dashboard to control room components
5. Monitor sensor data in real-time

## 🐛 Troubleshooting

- If the device doesn't connect to Wi-Fi, check credentials in the code
- If Blynk connection fails, verify the authentication token
- Ensure all hardware connections match the pin assignments in the code
- Check power supply stability for reliable operation

## 📄 License

This project is open source and available under the MIT License.

## 📞 Contact

For questions or support regarding this project, please contact the project maintainer.
