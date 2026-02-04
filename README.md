# ESP32 NRF24L01 Mesh Communication (PlatformIO)

## Project Overview
This project demonstrates robust mesh communication between multiple ESP32 and/or Arduino Uno devices using NRF24L01 radio modules, managed by the PlatformIO ecosystem. It provides a foundational framework for building wireless sensor networks, remote control systems, or other IoT applications requiring reliable, short-range radio communication. The primary goal is to establish flexible and scalable communication channels across various microcontrollers.

## Features
- **Multi-platform Support**: Compatible with ESP32 and Arduino Uno/Nano microcontrollers.
- **NRF24L01 Integration**: Utilizes the popular NRF24L01 2.4GHz radio transceiver for wireless communication.
- **PlatformIO Driven Development**: Easy setup, building, and uploading using the PlatformIO IDE and command-line tools.
- **Configurable Pin Assignments**: Flexible GPIO pin configurations for CE and CSN pins.
- **Transmitter/Receiver Examples**: Includes separate environments for transmitter (`tx`) and receiver (`rx`) configurations.
- **Reliable Communication**: Implements basic mechanisms for reliable data transfer (inherent to the RF24 library).

## Prerequisites
Before you begin, ensure you have the following:

### Hardware
- **ESP32 Development Boards**: At least two ESP32 dev kits for mesh communication testing.
- **NRF24L01 Modules**: One for each microcontroller.
- **Jumper Wires**: For connecting the NRF24L01 modules to the microcontrollers.
- **Optional: Arduino Uno/Nano**: If you wish to use Arduino boards instead of or in conjunction with ESP32.
- **Optional: 10uF - 100uF Capacitor**: Recommended across NRF24L01 VCC and GND for stable operation.

### Software
- **PlatformIO IDE**: Integrated with VS Code, or the PlatformIO Core CLI. Follow the installation guide [here](https://platformio.org/install).
- **VS Code (Recommended)**: For a comfortable development environment.

## Installation

1.  **Clone the Repository**:
    ```bash
    git clone https://github.com/your-username/esp32_rf24_project.git
    cd esp32_rf24_project
    ```

2.  **Open in PlatformIO (VS Code)**:
    Open the project folder in VS Code. The PlatformIO extension should automatically detect the project and install necessary libraries.

## Wiring (Generic ESP32 Dev Kit)

| NRF24L01 Pin | ESP32 Pin | Note |
| :--- | :--- | :--- |
| VCC | 3.3V | **Do NOT use 5V** |
| GND | GND | Common Ground |
| CE | GPIO 4 | Configurable |
| CSN | GPIO 5 | Configurable |
| SCK | GPIO 18 | VSPI SCK |
| MISO | GPIO 19 | VSPI MISO |
| MOSI | GPIO 23 | VSPI MOSI |
| IRQ | Not Connected | Optional |

## Wiring (Arduino Uno / Nano)

| NRF24L01 Pin | Arduino Pin | Note |
| :--- | :--- | :--- |
| VCC | 3.3V | **Do NOT use 5V** |
| GND | GND | Common Ground |
| CE | 9 | Configurable |
| CSN | 10 | Configurable |
| SCK | 13 | |
| MISO | 12 | |
| MOSI | 11 | |

> **Note:** If you have connection issues, try adding a 10uF - 100uF capacitor across VCC and GND on the NRF24L01 module.

## How to Build & Upload

Ensure your device is connected to your computer via USB.

### For ESP32
```bash
# Transmitter firmware
pio run -e tx -t upload

# Receiver firmware
pio run -e rx -t upload
```

### For Arduino Uno
```bash
# Transmitter firmware
pio run -e uno_tx -t upload

# Receiver firmware
pio run -e uno_rx -t upload
```

## Usage
After uploading the respective firmware to your ESP32 or Arduino boards, power them up. The transmitter board will send data, and the receiver board will listen for and display the received data (typically via Serial Monitor).

To monitor the serial output:
```bash
pio device monitor -e tx # For transmitter on ESP32
pio device monitor -e rx # For receiver on ESP32
pio device monitor -e uno_tx # For transmitter on Arduino Uno
pio device monitor -e uno_rx # For receiver on Arduino Uno
```
You can also use the Serial Monitor feature within the PlatformIO IDE in VS Code.

## Contributing
Contributions are welcome! If you have suggestions for improvements, new features, or bug fixes, please feel free to:
1.  Fork the repository.
2.  Create a new branch (`git checkout -b feature/YourFeature`).
3.  Make your changes.
4.  Commit your changes (`git commit -m 'Add some feature'`).
5.  Push to the branch (`git push origin feature/YourFeature`).
6.  Open a Pull Request.

## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
