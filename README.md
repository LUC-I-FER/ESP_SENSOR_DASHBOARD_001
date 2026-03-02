# RTOS-Based Multi-Sensor Data Acquisition System (ESP32)

## 1. Project Overview

This project implements a real-time multi-sensor data acquisition system using native FreeRTOS on the ESP32.

The system collects data from multiple sensors operating on different communication protocols, processes the data using RTOS-based task scheduling, and logs the results via UART using DMA.

The primary objective of this project was to demonstrate:

- Real-time task management
- Inter-task communication
- Peripheral driver abstraction
- Modular firmware architecture
- Deterministic multi-sensor handling

---

## 2. Hardware Components

- ESP32 Microcontroller
- MPU6050 (I2C – Accelerometer & Gyroscope)
- DHT11 (Custom single-wire protocol – Humidity & Temperature)
- Gas Sensor (ADC-based)
- RFID RC522 (SPI-based)
- UART interface for logging

---

## 3. System Architecture

The firmware is structured in a modular and scalable way:

src/
├── drivers/
│   ├── dma-UART/
│   │   ├── sender.cpp
│   │   └── sender.h
│   ├── dth/
│   │   ├── humidity.cpp
│   │   └── humidity.h
│   ├── gas/
│   │   ├── gas.cpp
│   │   └── gas.h
│   ├── mpu6050/
│   │   ├── mpu6050.cpp
│   │   └── mpu6050.h
│   └── RFID-RC522/
│       ├── RFID.cpp
│       └── RFID.h
│
├── protocols/
├── system/
├── task/
├── web/
└── main.cpp


### Architecture Philosophy

- Each sensor has its own driver module
- Each sensor runs in a dedicated FreeRTOS task
- Data is passed between tasks using queues
- Synchronization is handled using semaphores
- UART logging is non-blocking (DMA-based)
- Clear separation between:
  - Hardware layer (drivers)
  - Application layer (tasks)
  - System configuration

This structure allows easy scalability and maintainability.

---

## 4. System Flow

### Step 1: System Initialization

- Hardware peripherals initialized (I2C, SPI, ADC, UART)
- Drivers configured
- FreeRTOS tasks created
- Queues and semaphores initialized

---

### Step 2: Sensor Polling Tasks

Each sensor runs in its own FreeRTOS task with defined priority:

- MPU6050 Task → Reads motion data via I2C
- DHT11 Task → Decodes timing-based humidity protocol
- Gas Sensor Task → Reads ADC values
- RFID Task → Polls SPI for card detection

Each task:
- Reads sensor data periodically
- Packages data into structured format
- Sends data to a queue

---

### Step 3: Inter-Task Communication

- Sensor tasks push data into queues
- Logger task receives data from queues
- Mutex/Semaphore ensures safe access when needed

This prevents:
- Race conditions
- Shared resource corruption
- Blocking behavior between tasks

---

### Step 4: Data Logging

- Logger task formats collected data
- Uses DMA-based UART transmission
- Non-blocking output to serial terminal

---

## 5. RTOS Features Used

- Preemptive multitasking
- Task priorities
- Queues for inter-task communication
- Binary semaphores
- Deterministic periodic execution using vTaskDelay
- Modular task initialization
- Native FreeRTOS APIs

---

## 6. Communication Protocols Implemented

| Protocol | Usage |
|----------|--------|
| I2C | MPU6050 communication |
| SPI | RFID RC522 |
| ADC | Gas sensor analog reading |
| Custom timing protocol | DHT11 decoding |
| UART (DMA) | Logging |

---

## 7. Embedded Systems Concepts Demonstrated

### Real-Time Systems
- Task scheduling
- Priority management
- Deterministic behavior

### Concurrency
- Queue-based data transfer
- Semaphore-based synchronization
- Resource protection

### Low-Level Hardware Control
- Peripheral configuration
- Timing-sensitive signal decoding
- Direct register/peripheral handling

### Firmware Architecture
- Modular driver design
- Hardware abstraction
- Layer separation
- Scalable project structure

### Communication Protocol Implementation
- I2C master communication
- SPI device communication
- UART DMA usage
- Custom single-wire timing protocol

---

## 8. Engineering Skills Demonstrated

This project demonstrates proficiency in:

- Embedded C/C++
- FreeRTOS (native)
- Multi-threaded embedded design
- ESP32 firmware development
- PlatformIO CLI workflow
- Peripheral interfacing (I2C, SPI, UART, ADC)
- Memory-conscious embedded programming
- System-level debugging using serial logs
- Modular firmware architecture

---

## 9. Possible Enhancements

- Interrupt-driven sensor acquisition
- Watchdog integration
- Stack usage monitoring
- Power optimization
- Error handling framework
- Unit testing for drivers

---

## 10. Conclusion

This project reflects a production-style embedded firmware architecture that integrates multiple sensors in a real-time environment using proper task isolation, inter-task communication, and modular driver abstraction.

It demonstrates practical knowledge of RTOS-based embedded systems design and multi-protocol hardware integration.