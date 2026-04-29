# 🚀 End-to-Edge TinyML: Multi-Microcontroller Anomaly Detection Pipeline

This project demonstrates a complete Industrial IoT (IIoT) simulation for real-time predictive maintenance. It features a distributed multi-board architecture using Machine Learning at the edge (TinyML) to detect vibration anomalies in real-time.

## 🏗️ System Architecture

The system is distributed across three microcontrollers, demonstrating cross-architecture communication and real-time Digital Signal Processing (DSP).

1. **Sensor Node (ESP32_1):** - Generates simulated vibration data (Normal: 5Hz, Anomaly: 15Hz + Noise).
   - Transmits continuous float data via **Hardware UART** to the AI Gateway.
2. **AI Edge Gateway (ESP32_2):** - Acts as the central brain. Implements a **Real-time Sliding Window** algorithm (Overlap step = 1, Window size = 20) to process incoming UART streams.
   - Runs a quantized TensorFlow Lite model via `EloquentTinyML` to perform 1D inference.
   - Triggers alert signals via **SPI Protocol** to the Actuator Node.
3. **Actuator/Alarm Node (Arduino Uno):** - Configured as an **SPI Slave** with hardware interrupts (`ISR(SPI_STC_vect)`).
   - Receives binary triggers to simulate cutting off machine power or triggering an alarm with zero latency.

## 🛠️ Tech Stack & Tools
- **Framework:** PlatformIO (C/C++)
- **Machine Learning:** TensorFlow / Keras (Python 3)
- **TinyML Library:** EloquentTinyML
- **Communication Protocols:** UART (Serial2), Hardware SPI
- **Hardware:** ESP32 Core Board, ESP32 + 38-pin Base Shield, Arduino Uno R3

