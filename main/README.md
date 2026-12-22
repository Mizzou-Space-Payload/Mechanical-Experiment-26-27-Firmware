# Mechanical Experiment 2026–2027 Firmware

## Project Overview

This repository contains the firmware for the mechanical experiment subsystem of the Mizzou Space Program's 2026–2027 IREC payload.

The mechanical experiment is a fluid dynamics experiment designed to study how different liquids behave under high acceleration. Two liquids will be tested, with the intended liquids being drinking water and thickened water. Each liquid will be stored in a separate reservoir and flow through a microchannel system instrumented with pressure transducers to measure pressure changes throughout the flow path.

The firmware is responsible for acquiring pressure measurements from the sensors and recording the collected data to a microSD card for post-flight analysis.


## Hardware & Software

### Hardware
- **Microcontroller:** ESP32-S3 development board
- **Pressure Sensors:** Four Amphenol/NovaSensor NPI-19J-030A2 digital pressure sensors
- **I²C Multiplexer:** Adafruit TCA9548A 8-channel I²C multiplexer
- **Data Storage:** microSD card module using SPI communication

The four pressure sensors share the same I²C address. The TCA9548A multiplexer allows the microcontroller to communicate with each sensor independently by selecting its corresponding channel.

### Software
- **Framework:** ESP-IDF v5.5.5
- **Language:** C
- **RTOS:** FreeRTOS
- **Development Environment:** ESP-IDF Eclipse IDE

## Firmware Architecture

The firmware uses a task-based architecture with FreeRTOS. Sensor acquisition and data logging are handled by separate tasks to prevent storage operations from interfering with pressure measurements.

### Main Components

**1. Main Application (`app_main`)**
- Initializes the shared I²C and SPI buses.
- Creates the pressure data queue.
- Initializes and starts the required FreeRTOS tasks.
- Coordinates the initial application setup.

**2. Pressure Acquisition Task(Sensor Task)**
- Initializes the pressure sensors and I²C multiplexer.
- Sequentially selects each multiplexer channel and reads its corresponding pressure sensor.
- Packages the acquired pressure measurements into a data packet.
- Sends completed data packets to the logger queue.

**3. Logger Task**
- Initializes the microSD card and file system.
- Receives pressure data packets from the acquisition task through a FreeRTOS queue.
- Writes collected measurements to the microSD card for later analysis.

### Drivers & Shared Modules

- **NPI-19 Driver:** Handles communication with the NPI-19 pressure sensors and retrieves pressure measurements.
- **TCA9548A Driver:** Controls the I²C multiplexer and selects individual sensor channels.
- **I²C Bus Module:** Initializes and provides access to the shared I²C bus.
- **SPI Bus Module:** Initializes and provides access to the shared SPI bus.

### Data Flow

Pressure Acquisition Task → FreeRTOS Queue → Logger Task → microSD Card

The acquisition and logging tasks operate independently, communicating through a shared queue. This allows pressure measurements to continue while the logger handles storage operations.

## Repository Structure

```text
main/
├── Mechanical-Experiment-26-27-Firmware.c
├── tasks/
│   ├── pressure_task.c
│   └── logger_task.c
├── drivers/
│   ├── npi19_driver.c
│   └── tca9548a.c
└── common/
    ├── i2c_bus.c
    ├── i2c_bus.h
    ├── spi_bus.c
    └── spi_bus.h
```

*The repository structure may expand as additional functionality is implemented.*

## Development & Contribution Guidelines

All firmware development should follow the repository's GitHub pull request workflow.

### Branching
- Do not make changes directly to the `main` branch.
- Create a separate branch for each feature, bug fix, or task.
- Keep branches focused on the changes being implemented.

### Pull Requests
- All changes must be submitted through a pull request (PR).
- PRs require review and approval before merging.
- Include a clear description of what was changed and why.
- Identify any relevant testing performed and any remaining issues.
- Keep pull requests reasonably small and focused so changes are easier to review.

### Coding Guidelines
- Use C and follow the existing ESP-IDF project conventions.
- Keep hardware drivers separate from application tasks.
- Use the existing shared bus modules rather than independently initializing I²C or SPI peripherals in individual drivers.
- Use FreeRTOS queues for communication between tasks where appropriate.
- Avoid unnecessary dynamic memory allocation; prefer static allocation when practical.
- Document function interfaces and important implementation details.
- Communicate with the project lead before making changes to shared interfaces or firmware architecture.

### Before Submitting a PR
- Build the project successfully using ESP-IDF.
- Check that new source files are included in the appropriate `CMakeLists.txt`.
- Verify that changes do not break existing modules or interfaces.
- Make sure the PR description explains the purpose of the changes.

## Project Goals

The primary goal of this firmware is to reliably collect and store pressure measurements throughout the mechanical experiment during high-acceleration flight conditions. The collected data will be used to evaluate how the two test liquids behave as they move through the microchannel system under acceleration.
