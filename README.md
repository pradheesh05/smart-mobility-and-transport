🚦 Smart Traffic Monitoring and Real-Time Congestion Alert System

Smarter Traffic. Safer Roads.

📌 Project Overview

The Smart Traffic Monitoring and Real-Time Congestion Alert System is a low-cost, sensor-based solution designed to monitor vehicle movement at a four-road intersection and provide real-time traffic congestion alerts.

The system uses four IR sensors to detect vehicles, an HC-SR04 ultrasonic sensor to identify nearby obstructions, and an Arduino Nano to collect sensor data. A laptop processes the readings and displays traffic conditions through a live dashboard.

It also uses an LCD, LED, and buzzer to provide visual and audio alerts for congestion, road obstructions, and emergency vehicles.

🎯 Objectives

- Detect vehicles on four different roads.
- Monitor and estimate traffic density.
- Identify road obstructions.
- Generate real-time congestion alerts.
- Provide emergency vehicle notifications.
- Develop an affordable and scalable traffic monitoring solution.

🛠️ Technologies & Components Used

- Arduino Nano
- IR Obstacle Sensors (4)
- HC-SR04 Ultrasonic Sensor
- 16×2 LCD Display
- LED
- Buzzer
- Laptop
- Arduino IDE (C/C++)
- Jumper Wires and Breadboard

⚙️ Working Principle

1. Vehicle Detection: Four IR sensors detect vehicles approaching the intersection.
2. Distance Measurement: The ultrasonic sensor measures the distance of nearby objects.
3. Data Processing: Arduino Nano collects sensor readings and sends them to a laptop.
4. Traffic Analysis: The laptop estimates traffic density for each road.
5. Event Integration: Simulated mobile inputs report traffic events, road obstructions, and emergency vehicles.
6. Alert Generation: The LCD, LED, buzzer, and live dashboard display the traffic status and alerts.

📊 Traffic Density Classification

Traffic Level| Vehicle Count
🟢 Low| 0–2 vehicles
🟡 Medium| 3–5 vehicles
🔴 High| 6 or more vehicles

🚨 Alert System

The system follows this alert priority:

1. Emergency Vehicle
2. Road Obstruction
3. Traffic Congestion
4. Traffic Event
5. Normal Condition

- LED: Provides visual alerts.
- Buzzer: Provides audio alerts.
- LCD: Displays traffic information and alert messages.
- Dashboard: Shows the traffic density of all four roads.

📱 Mobile Event Integration

Three simulated mobile inputs are included:

- PHONE01: Traffic Event
- PHONE02: Road Obstruction
- PHONE03: Emergency Vehicle

🌍 Applications

- Smart city traffic management.
- Busy road intersections.
- College and industrial campuses.
- Hospital and emergency routes.
- School and market surroundings.
- Smart mobility and IoT demonstrations.

🚀 Future Scope

- AI-based traffic prediction.
- Real-time mobile application integration.
- GPS-based traffic monitoring.
- Automatic traffic signal control.
- Emergency vehicle priority management.

⚠️ Project Limitations

- The prototype is developed at model scale.
- IR sensors can be affected by ambient light and surface reflectivity.
- The ultrasonic sensor covers one direction.
- Mobile phone inputs are simulated.
- Real-world deployment requires weatherproof sensors and proper calibration.

👩‍💻 Project Team

Team Twin Victus

- Janani R
- Pradheesh M
- Hanshini V
- Vishwa Bharathi C
- Dharaneesh R S

🎓 Institution

KPR Institute of Engineering and Technology (Autonomous)
Coimbatore, Tamil Nadu.

🌱 Sustainable Development Goal

This project supports SDG 11 – Sustainable Cities and Communities by promoting safer, smarter, and more efficient traffic monitoring.

---

💡 Smarter Traffic. Safer Roads. 🚦

Developed as a Mini Project.
