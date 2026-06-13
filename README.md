# 🚀 End-to-Edge TinyML: Multi-Microcontroller Anomaly Detection Pipeline

A distributed, real-time predictive maintenance pipeline that runs an Edge AI model to detect vibration anomalies. It uses TensorFlow Lite for Microcontrollers on multiple microcontrollers communicating via UART and SPI.

---

## 📐 1. Architecture

The system utilizes three physical microcontrollers running distinct roles in a real-time signal processing and alarm actuation loop:

```mermaid
graph TD
    subgraph Vibration Source [esp32_1]
        Transmitter[main_esp1_transmitter.cpp] -->|Simulates 5Hz Normal / 15Hz Anomaly| UART[Hardware UART Serial2]
    end

    subgraph Edge AI Brain [esp32_2]
        UART -->|Reads telemetry stream| TinyMLNode[main_esp2_tinyml.cpp]
        TinyMLNode -->|20-Sample Sliding Window| TFLite[TensorFlow Lite / EloquentTinyML]
        TFLite -->|Anomaly Decision| SPIMaster[SPI Master Controller]
    end

    subgraph Actuator / Alarm Node [uno]
        SPIMaster -->|SPI Protocol CS/SCK/MOSI| SPISlave[main_uno_receiver.cpp]
        SPISlave -->|SPI Interrupt Service Routine ISR| Alarm[Alarm Buzzer / Relay Trip]
    end
```

---

## 🔄 2. Workflow

1. **Telemetry Generation**: The Sensor Node (`esp32_1`) simulates machine vibration data. Normal operations are represented by a clean 5Hz wave, while failures trigger 15Hz waves mixed with synthetic noise. This floats stream is emitted continuously over its UART TX pin.
2. **Sliding Window Processing**: The AI Edge Gateway (`esp32_2`) listens to the serial UART stream. As data points arrive, they are queued into a 20-float sliding window buffer.
3. **Edge Inference**: Once the window buffer is full, the ESP32 passes the vector to the quantized TensorFlow Lite model.
4. **Hardware Handshake**: If the model output exceeds 0.5 (representing an anomaly detection event):
   - ESP32_2 lights up its onboard warning LED.
   - ESP32_2 pulls the SPI Chip Select pin LOW and transmits a binary `1` over the SPI bus.
5. **Zero-Latency Shutdown**: The Actuator Node (`Arduino Uno`) operates as an SPI Slave. The incoming SPI transmission triggers an internal hardware interrupt (`ISR(SPI_STC_vect)`), instantly lighting up alarm indicators or tripping a safety relay to cut machine power.

---

## 🛠️ 3. Tool Techstack

* **Build Platform**: PlatformIO Core (C/C++).
* **Machine Learning Library**: `EloquentTinyML` (TensorFlow Lite for Microcontrollers wrapper).
* **ML Training Engine**: TensorFlow, Keras (Python 3).
* **Communication Protocols**: UART (inter-ESP32 Serial2), SPI (ESP32-to-Arduino Master-Slave bus).
* **Hardware Requirements**:
  - 2x ESP32 dev boards (e.g. ESP32 Doit DevKit v1).
  - 1x Arduino Uno R3.
  - Jumper wires and breadboard.

---

## 🗂️ 4. Project Structure

```
Tiny-Anomaly-Detection/
├── include/                       # Shared header files
├── lib/                           # Shared vendor libraries
├── model/                         # Saved Keras model files and conversion scripts
├── src/
│   ├── main_create_data.cpp       # Telemetry generation helper script
│   ├── main_esp1_transmitter.cpp  # ESP32_1 Sensor node transmitter firmware
│   ├── main_esp2_tinyml.cpp      # ESP32_2 AI Edge Gateway firmware (runs TFLite)
│   └── main_uno_receiver.cpp      # Arduino Uno Actuator SPI receiver firmware
├── python_script/                 # Python scripts for training TensorFlow 1D models
├── platformio.ini                 # PlatformIO build configuration for three environments
└── README.md                      # Main project documentation
```

---

## 🚀 5. How to Setup

### 1. Hardware Pin Connections
Connect the microcontrollers using this wiring map:

*   **UART Bus (Sensor ➡ AI Gateway)**:
    *   ESP32_1 (Transmitter) **Pin 17 (TX2)** ➡ ESP32_2 (AI Gateway) **Pin 16 (RX2)**
    *   Connect the Ground (GND) pins of both ESP32 boards together.
*   **SPI Bus (AI Gateway ➡ Arduino Uno)**:
    *   ESP32_2 (SPI Master) **Pin 23 (MOSI)** ➡ Arduino Uno **Pin 11 (MOSI)**
    *   ESP32_2 (SPI Master) **Pin 18 (SCK)** ➡ Arduino Uno **Pin 13 (SCK)**
    *   ESP32_2 (SPI Master) **Pin 5 (SS/CS)** ➡ Arduino Uno **Pin 10 (SS/CS)**
    *   Connect ESP32 Ground (GND) to Arduino Uno Ground (GND).

---

### 2. Compile and Deploy Firmwares
Navigate to the `Tiny-Anomaly-Detection` directory. Flash each environment onto the connected target boards:

```bash
# 1. Flash the Sensor Transmitter (ESP32_1)
pio run -e esp32_1 -t upload

# 2. Flash the AI Edge Gateway (ESP32_2)
pio run -e esp32_2 -t upload

# 3. Flash the Actuator Receiver (Arduino Uno)
pio run -e uno -t upload
```
*(Verify your system `/dev/ttyUSB` or COM ports in `platformio.ini` match your connected devices before uploading)*
