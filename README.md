# Bidirectional CAN Bus Communication Using Arduino Mega & MCP2515

![Arduino](https://img.shields.io/badge/Platform-Arduino%20Mega%202560-00979D?logo=arduino) ![Protocol](https://img.shields.io/badge/Protocol-CAN%20Bus%20\(500%20kbps\)-blue) ![Controller](https://img.shields.io/badge/Controller-MCP2515%20\(SPI\)-orange) ![Academic Year](https://img.shields.io/badge/Academic%20Year-2026--2027-brightgreen)

**Design and Implementation of a Two-Way CAN Bus Communication System Using Arduino Mega**\
Submitted by **Ratnadip Sanjay Patil**\
Department of Electrical Engineering, **AISSMS IOIT, Pune**

---

## 📌 Overview

This project implements a bidirectional **Controller Area Network (CAN)** Bus communication system using two **Arduino Mega 2560** boards and **MCP2515** CAN controller modules. Both nodes operate independently on a shared CAN Bus (`CANH` and `CANL`) at **500 kbps** using unique 11-bit standard CAN identifiers (`0x101` and `0x102`).

> **Note on Implementation:** The project report documents both a **Push-Button + 16×2 LCD** hardware architecture and a **Serial Monitor** messaging implementation included in the firmware. This README covers both so you can easily reproduce or extend either setup.

---

## ✨ Features

* **Bidirectional Communication:** Both Node 1 (`0x101`) and Node 2 (`0x102`) can independently transmit and receive messages.
* **Unique Node Addressing:** Uses standard 11-bit CAN IDs with receiver-ID validation in the payload.
* **Message Counter:** Tracks transmitted and received messages sequentially.
* **SPI Interfacing:** Connects Arduino Mega 2560 boards to MCP2515 modules via hardware SPI.
* **Scalable Architecture:** Easily extendable to support additional CAN nodes on the same bus.

---

## 🛠️ Hardware Requirements

| Component | Quantity | Description |
| :--- | :---: | :--- |
| **Arduino Mega 2560** | 2 | Microcontroller boards (Node 1 & Node 2) |
| **MCP2515 CAN Modules** | 2 | CAN controller & transceiver (8 MHz crystal) |
| **16×2 LCD Displays** | 2 | Optional visual output for Sender/Receiver ID & message |
| **Push Buttons** | 2 | Optional trigger for predefined messages |
| **120Ω Termination Resistors** | 2 | Connected across `CANH` and `CANL` at both ends of the bus |
| **220Ω Resistors** | As required | For LCD backlight / current limiting |
| **Jumper Wires** | As required | Circuit connections |
| **USB Cables** | 2 | Programming & Serial Monitor communication |

---

## 💻 Software Requirements

* [Arduino IDE](https://www.arduino.cc/en/software)
* **SPI Library** (built-in)
* **MCP_CAN Library** (for MCP2515 controller)
* **LiquidCrystal Library** (for 16×2 LCD integration)

---

## 🔌 Hardware Connections

### 1. MCP2515 to Arduino Mega 2560 (Same for Both Nodes)

| MCP2515 Pin | Arduino Mega 2560 Pin |
| :--- | :--- |
| `VCC` | `5V` |
| `GND` | `GND` |
| `CS` (Chip Select) | `D53` |
| `SO` (MISO) | `D50` |
| `SI` (MOSI) | `D51` |
| `SCK` (Clock) | `D52` |
| `INT` (Interrupt) | `D2` |

### 2. CAN Bus Line

Connect `CANH` of Node 1 to `CANH` of Node 2, and `CANL` of Node 1 to `CANL` of Node 2. Place a **120Ω termination resistor** between `CANH` and `CANL` at each end of the bus.

### 3. Push Button Connections (Hardware Setup)

| Node | Arduino Pin | Connection |
| :--- | :--- | :--- |
| **Node 1** | Digital Pin `2` | Push button to `GND` |
| **Node 2** | Digital Pin `2` | Push button to `GND` |

*(Note: If using the `INT` pin on MCP2515 and the push button simultaneously, reassign one of them to a different digital pin to avoid pin conflict.)*

---

## ⚙️ CAN Communication Configuration

| Parameter | Configuration |
| :--- | :--- |
| **CAN Controller** | MCP2515 |
| **Communication Speed** | `500 kbps` |
| **CAN Frame Type** | Standard CAN (11-bit) |
| **Oscillator Frequency** | `8 MHz` |
| **Interface** | SPI |
| **Node 1 ID** | `0x101` |
| **Node 2 ID** | `0x102` |

### Data Frame Payload Format (Serial Implementation)

| Byte Index | Description |
| :---: | :--- |
| `Byte 0` | Receiver Node ID (lower byte, e.g., `0x02` or `0x01`) |
| `Byte 1` | Message Counter (`txCounter`) |
| `Bytes 2–7` | Message Characters (up to 6 characters max) |

---

## 📂 Suggested Repository Structure

```text
├── node1/
│   └── node1.ino      # Firmware for Node 1 (ID: 0x101)
├── node2/
│   └── node2.ino      # Firmware for Node 2 (ID: 0x102)
├── img's & block diagrams/
│   ├── block_diagram.png  # Add your block diagram here
│   └── wiring_diagram.png # Add your circuit diagram here
└── README.md
```

---

## 🚀 How to Run

1. **Install Libraries:** Open Arduino IDE and install the **MCP_CAN** library via Library Manager (or from GitHub).
2. **Wire the Hardware:** Connect both Arduino Mega boards to their respective MCP2515 modules and link `CANH`/`CANL` with 120Ω termination resistors.
3. **Upload Firmware:**
   * Upload `node1_can.ino` to **Node 1** (`MY_NODE_ID = 0x101`, `PEER_ID = 0x102`).
   * Upload `node2_can.ino` to **Node 2** (`MY_NODE_ID = 0x102`, `PEER_ID = 0x101`).
4. **Open Serial Monitors:** Set baud rate to **9600** on both COM ports.
5. **Send Messages:** Type a message (up to **6 characters**) in Node 1's Serial Monitor and press Enter. Observe it received on Node 2 along with the Sender ID, Receiver ID, and Message Counter.

---

## 📊 Expected Output

### Hardware (Push Button + LCD Mode)

| Operation | Expected Output |
| :--- | :--- |
| Press Node 1 button | Transmits `"Hey N2"` with Sender ID `0x101` |
| Press Node 2 button | Transmits `"Hey N1"` with Sender ID `0x102` |

### Serial Monitor Mode

```text
----------------------------
SENDER ID: 0x101
RECEIVER ID: 0x102
MESSAGE COUNTER: 1
SENT MESSAGE: Hello
STATUS: MESSAGE SENT
```

---

## ⚠️ Limitations

* Currently supports only two communication nodes.
* Message counters are stored in RAM and reset upon Arduino restart.
* Application-level acknowledgement (ACK) and retransmission are not yet implemented.
* Serial messages are limited to 6 characters per CAN frame.

---

## 🔮 Future Scope

* Add more CAN nodes to form a multi-node network.
* Implement application-level acknowledgement, retransmission, and error detection.
* Store message counters permanently in **EEPROM**.
* Integrate real-time sensor data transmission over the CAN Bus.
* Support longer messages via multi-frame CAN transmission.
* Develop a graphical monitoring dashboard.

---

## 📄 License

This project is open-source and available for educational and academic purposes.