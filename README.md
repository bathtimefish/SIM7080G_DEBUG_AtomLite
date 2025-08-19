# SIM7080G Debug Tool for M5 ATOM Lite

A comprehensive debugging and testing tool for SIM7080G LTE-M/NB-IoT communication module using M5 ATOM Lite microcontroller.

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=flat&logo=Arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-000000?style=flat&logo=Espressif&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-blue.svg)

[日本語版はこちら](README_JP.md)

## Overview

This project provides an interactive testing and debugging environment for the SIM7080G LTE-M/NB-IoT module connected to an M5 ATOM Lite via **UART serial communication**. The tool communicates with the SIM7080G using AT commands through a dedicated UART interface, enabling comprehensive diagnostics, communication tests, and troubleshooting capabilities for IoT device development.

### Communication Architecture
- **Protocol**: AT Commands over UART
- **Interface**: Hardware Serial (HardwareSerial port 2)
- **Baud Rate**: 115200 bps (configurable for debugging)
- **Data Format**: 8 data bits, No parity, 1 stop bit (8N1)

## Features

### Core Functionality
- **Interactive Menu System**: Serial monitor-based command interface
- **Real-time Communication Monitoring**: Live display of AT command exchanges
- **Comprehensive Diagnostics**: 10 different test modes covering all aspects
- **Automatic Retry Logic**: Built-in error handling and retry mechanisms
- **Hardware Connection Validation**: Pin connectivity and signal tests

### Test Modes

| Mode | Function | Description |
|------|----------|-------------|
| **1** | Basic Info | Device information, firmware version, IMEI, SIM status |
| **2** | Network Settings | Operator configuration, frequency bands, network mode |
| **3** | Signal Quality | RSSI measurement, cell information |
| **4** | Registration Status | LTE-M/NB-IoT network registration verification |
| **5** | APN Settings | Access point configuration for data communication |
| **6** | Factory Reset | Module initialization with confirmation prompt |
| **7** | Custom AT Command | Direct AT command execution |
| **8** | Full Diagnostic | Complete automated test suite |
| **9** | Communication Debug | Baud rate testing, pin connectivity verification |
| **0** | Data Connection Test | Real data connection establishment and IP assignment |

## Hardware Requirements

### Components
- **M5 ATOM Lite** (ESP32-based microcontroller)
- **SIM7080G Module** (LTE-M/NB-IoT communication module)
- **Grove Cables** or jumper wires for connections
- **LTE-M/NB-IoT compatible SIM card**

### UART Connection Details

The M5 ATOM Lite communicates with the SIM7080G module through a **Hardware UART interface**. The connection uses standard RX/TX cross-over wiring:

| M5 ATOM Lite | SIM7080G | Cable Color | Signal Direction | Description |
|--------------|----------|-------------|------------------|-------------|
| GPIO26 (RX) | TX | White | SIM7080G → ATOM | Data from module to microcontroller |
| GPIO32 (TX) | RX | Yellow | ATOM → SIM7080G | Commands from microcontroller to module |
| GND | GND | Black | - | Common ground reference |
| 5V | VCC | Red | ATOM → SIM7080G | Power supply (5V required) |

**Important UART Setup:**
```cpp
// Hardware Serial configuration in code
HardwareSerial sim7080Serial(2);  // Use UART2
sim7080Serial.begin(115200, SERIAL_8N1, SIM7080_TX_PIN, SIM7080_RX_PIN);

#define SIM7080_TX_PIN 32  // ATOM Lite TX → SIM7080 RX
#define SIM7080_RX_PIN 26  // ATOM Lite RX ← SIM7080 TX
```

**Grove Connector Mapping:**
If using M5 ATOM Lite's Grove connector:
- **White wire (SDA/GPIO26)**: Connect to SIM7080G TX
- **Yellow wire (SCL/GPIO32)**: Connect to SIM7080G RX
- **Black wire (GND)**: Connect to SIM7080G GND  
- **Red wire (5V)**: Connect to SIM7080G VCC

## Software Requirements

### Development Environment
- **Arduino IDE** 1.8.0 or later
- **ESP32 Board Package** for Arduino IDE

### Required Libraries
```
M5Atom library
```

Install via Arduino Library Manager:
1. Open Arduino IDE
2. Go to **Sketch** → **Include Library** → **Manage Libraries**
3. Search for "M5Atom" and install

## Installation

1. **Clone or Download** this repository
```bash
git clone https://github.com/yourusername/SIM7080G_DEBUG_AtomLite.git
```

2. **Open** `SIM7080G_DEBUG_AtomLite.ino` in Arduino IDE

3. **Select Board**: Tools → Board → ESP32 Arduino → M5Stick-C

4. **Select Port**: Tools → Port → (your device port)

5. **Upload** the sketch to your M5 ATOM Lite

## Usage

### Initial Setup
1. Connect the SIM7080G module to M5 ATOM Lite as per wiring diagram
2. Insert LTE-M/NB-IoT compatible SIM card into SIM7080G
3. Power on the M5 ATOM Lite
4. Open Serial Monitor (115200 baud)

### Basic Operation
1. The system will automatically test AT communication on startup
2. Select test mode by entering numbers 0-9 in Serial Monitor
3. For custom AT commands, type them directly (e.g., `AT+CSQ`)
4. Use the physical button for quick signal quality check

### Data Connection Test (Mode 0)
The most comprehensive test that:
- Verifies network registration
- Attempts data connection activation (up to 10 retries)
- Performs radio reset if needed
- Validates IP address assignment
- Tests connection stability

## Troubleshooting

### Common Issues

**No Response from SIM7080G**
- Verify wiring connections
- Check power supply (5V required)
- Try Communication Debug mode (9)
- Ensure SIM card is properly inserted

**Data Connection Fails**
- Check signal strength (Mode 3)
- Verify APN settings (Mode 5)
- Confirm SIM card has data plan
- Try different location for better signal

**Intermittent Communication**
- Check cable connections
- Try different baud rates in Debug mode
- Verify Grove connector pins

### Debug Commands
```
Mode 9: Communication Debug
- Tests multiple baud rates
- Validates pin connectivity
- Provides detailed troubleshooting

Mode 8: Full Diagnostic
- Comprehensive system analysis
- Network scan (takes 2-3 minutes)
- Complete status report
```

## Technical Specifications

| Parameter | Value |
|-----------|-------|
| **Microcontroller** | ESP32 (M5 ATOM Lite) |
| **Communication Module** | SIM7080G |
| **Protocol** | LTE-M / NB-IoT |
| **UART Settings** | 115200 bps, 8N1 |
| **Power Supply** | 5V via USB or Grove |
| **Operating Temperature** | -40°C to +85°C |

## API Reference

### Key Functions

```cpp
void sendATCommand(String command)    // Send AT command and display response
void basicInfo()                     // Execute basic information tests
void signalQuality()                 // Measure signal strength and quality
void dataConnectionTest()            // Comprehensive data connection test
String checkConnectionStatus()       // Verify current IP assignment
void communicationDebug()           // Debug communication issues
```

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/improvement`)
3. Commit changes (`git commit -am 'Add new feature'`)
4. Push to branch (`git push origin feature/improvement`)
5. Create Pull Request

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- M5Stack for the excellent ATOM Lite hardware
- SIMCom for SIM7080G module documentation
- Arduino community for libraries and support

## Contact

For questions, issues, or contributions, please open an issue on GitHub.

---

**Note**: This tool is designed for development and debugging purposes. Ensure proper testing before deploying in production environments.