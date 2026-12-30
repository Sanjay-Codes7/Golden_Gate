# 🚑 GOLDEN GATE
### Ambulance Travel Smoothen System

**KAIROS 2027 | Hackathon Project**

---

## 🌟 Project Overview

Golden Gate is an IoT-based Smart Ambulance Traffic Management System designed to reduce the time ambulances spend waiting in traffic and improve emergency transportation.

During medical emergencies, every second matters. However, traffic congestion, red signals, delayed driver responses, and the lack of coordination between traffic junctions can prevent ambulances from reaching hospitals on time.

Golden Gate aims to bridge this gap by integrating embedded hardware, wireless communication, GPS tracking, and software-based traffic management to create a smarter and more coordinated emergency transportation system.

## 🚨 Problem Statement

Ambulances frequently face challenges while navigating through congested roads:

- Traffic signals remain red even when an ambulance approaches.
- Drivers may hear emergency sirens too late.
- Manual traffic clearance causes additional delays.
- Lack of communication between ambulances and traffic junctions.
- Limited coordination between traffic authorities and emergency services.

## 💡 Our Proposed Solution

Golden Gate introduces an intelligent communication system connecting ambulances, traffic junctions, nearby drivers, and traffic authorities.

### Key Features

**1. Smart Traffic Signal Coordination**
- Detects approaching ambulances through GPS-based location information.
- Communicates with junction controllers using LoRa.
- Coordinates signal changes to prioritize ambulance movement.
- Prevents conflicting green signals.

**2. Driver Alert System**
- Sends alerts to nearby drivers along the ambulance route.
- Provides voice and message notifications.
- Encourages drivers to make way when it is safe.

**3. Authority Control Portal**
- Displays active ambulance trips.
- Monitors traffic signal status.
- Shows hospital destinations and estimated arrival times.
- Provides signal override and event history features.

**4. Emergency Priority Management**
- Supports emergency priority selection.
- Prioritizes critical emergencies.
- Considers estimated arrival and distance information.

## ⚙️ System Architecture

The proposed system consists of two primary hardware units:

### Ambulance Unit
- ESP32 DevKit
- NEO-6M GPS Module
- SX1276 LoRa Module
- Emergency Push Button
- Priority Selection Button
- Battery Backup

### Traffic Junction Unit
- ESP32 DevKit
- SX1276 LoRa Module
- LED-based Traffic Signal Model
- 220Ω Resistors
- Buzzer

### Communication Flow

GPS Module → Ambulance ESP32 → LoRa Communication → Junction ESP32 → Traffic Signal Model

The junction unit is also designed to communicate with the cloud platform and authority dashboard through Wi-Fi.

## 🛠️ Technologies Used

| Category | Technologies |
|---|---|
| Microcontroller | ESP32 |
| Programming | Embedded C/C++ |
| GPS Tracking | NEO-6M, TinyGPSPlus |
| Wireless Communication | LoRa SX1276 |
| Web Development | HTML, JavaScript |
| Mapping | Leaflet.js |
| Development Environment | Arduino IDE |
| Planned Cloud Platform | AWS |

## ☁️ Planned AWS Cloud Integration

The proposed cloud architecture includes:

- **AWS IoT Core:** Device communication and connectivity.
- **AWS Lambda:** Backend processing and priority management.
- **Amazon API Gateway:** API communication.
- **Amazon DynamoDB:** Trip and device information storage.
- **Amazon Cognito:** Authentication and role-based access.
- **Amazon CloudWatch:** Monitoring and logging.

## 🔄 Working Principle

1. The ambulance crew selects the emergency priority and destination hospital.
2. The GPS module determines the ambulance's current location.
3. The ambulance ESP32 processes the location and priority information.
4. The information is transmitted to the junction unit through LoRa.
5. The junction controller verifies the received message and coordinates the traffic signal sequence.
6. Drivers along the ambulance route receive alerts to clear the road when safe.
7. The authority portal is designed to provide officials with trip information and estimated arrival time.

## 🔐 Safety and Reliability

Golden Gate considers safety and reliability through:

- Prevention of conflicting green signals.
- Message verification and replay protection.
- Watchdog-based controller recovery.
- Automatic return to the normal traffic signal cycle when communication fails.
- Provision for police override.

## 📊 Current Development Status

The project is developed as a hardware and software prototype.

- Ambulance and junction hardware prototypes demonstrate the proposed communication and traffic signal coordination.
- Web interfaces provide simulated traffic and trip information.
- Cloud integration is part of the proposed architecture and is not yet connected to the prototype.
- Real-world traffic signal deployment requires integration with approved traffic controllers and authorization from relevant authorities.

## 🚀 Future Scope

- Multi-junction Green Corridor coordination.
- Integration with navigation applications.
- AI-assisted traffic-aware route selection.
- Camera-based traffic density monitoring.
- Hospital emergency room readiness updates.
- Support for fire engines and rescue vehicles.
- Regional-language voice alerts.
- Vehicle-to-Infrastructure communication.

## 👥 Team Information

**Team Name:** Moorthy and Gang

**Institution:** Sathyabama Institute of Science and Technology, Chennai

**Team Lead:** Sanjay S

**Team Members:**
- A R Ambrose Jeyshiv
- R S Hari Haran
- Harshith Kevin
- Sai Aravinth

## 🏆 Event

**KAIROS 2027 | Golden Gate**

Building a smarter approach to emergency transportation through IoT, embedded systems, and intelligent traffic coordination.

---

*Golden Gate aims to make emergency transportation more coordinated, responsive, and efficient.*
