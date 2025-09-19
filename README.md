# Embedded Systems Projects

This repository contains two embedded systems projects built using the **NXP FRDM-K64F board** with the **Mbed OS** framework:

1. **Distance Sensor with Visual & Audio Feedback**  
2. **Aware Headphones – Noise-Aware Music Stopper**

---

## 📡 Project 1: Distance Sensor

### Overview
The **Distance Sensor project** uses an **HC-SR04 ultrasonic sensor** to measure distance and provide feedback through:
- An **LCD display** for real-time distance updates.  
- On-board RGB LEDs to indicate movement direction.  
- External LEDs (green and red) to provide warnings based on configurable thresholds.  

This system can be used for safety applications such as **proximity alerts, obstacle detection, or interactive installations**.

### Features
- **User Input:** Distance threshold entered via a **4x4 Keypad**.  
- **Ultrasonic Sensor (HC-SR04):** Continuous distance measurement.  
- **LCD Display (16x2):** Displays current distance.  
- **RGB LED Indicators:**
  - Blue: Object moving away.  
  - Cyan/Yellow: Object moving closer.  
  - White: No movement.  
- **External Breadboard LEDs:**
  - Green when object is within the last 1/3 of set distance.  
  - Red blinks with increasing intensity as the object gets closer.  
  - Solid red when object is very close.  

### File
- [`distance_sensor.c`](./distance_sensor.c)

---

## 🎧 Project 2: Aware Headphones

### Overview
The **Aware Headphones project** enhances user safety by monitoring environmental noise.  
When a **loud sound** (e.g., car horn, siren) exceeds a user-defined threshold, the system:  
- **Stops the music**,  
- **Notifies the user** with a buzzer and LCD alert,  
- Requires a **hand gesture** confirmation (via ultrasonic sensor) before resuming.  

This project demonstrates **audio safety augmentation** for headphone users in traffic-heavy or hazardous environments.

### Features
- **Microphone Input:** Continuously samples environmental sound.  
- **User Input:** Stop-level threshold entered via **4x4 Keypad**.  
- **LCD Display (16x2):** Shows max noise level and stop threshold.  
- **Buzzer:** Alerts the user when noise exceeds the threshold.  
- **MAX7219 LED Matrix Display:**
  - Shows "Play" symbol during normal operation.  
  - Shows "Stop" symbol when dangerous noise is detected.  
- **Ultrasonic Sensor (HC-SR04):** Requires user to wave their hand (distance < 10 cm) to confirm awareness before music resumes.  
- **RGB LED Indicators:** Change color based on microphone input state.  

### File
- [`aware_headphone.c`](./aware_headphone.c)

---

## 🛠️ Hardware Requirements
Both projects use the following components (some overlap):

- NXP FRDM-K64F Board  
- HC-SR04 Ultrasonic Distance Sensor  
- 16x2 LCD (TextLCD)  
- 4x4 Keypad  
- RGB LEDs (onboard & breadboard)  
- MAX7219 LED Matrix (for Aware Headphones)  
- Microphone module (analog + digital output)  
- Passive buzzer  

---

## 🚀 Getting Started

### Setup
1. Install [Mbed Studio](https://os.mbed.com/studio/) or [Mbed CLI](https://os.mbed.com/docs/mbed-os/v6.15/build-tools/mbed-cli.html).  
2. Import the project into your Mbed workspace.  
3. Connect the required hardware according to pin mappings in the code.  
4. Compile and flash the binary to your FRDM-K64F board.  

### Running
- **Distance Sensor:** Enter a distance limit via the keypad, then observe LED and LCD responses as you move objects.  
- **Aware Headphones:** Enter a noise threshold via keypad, play music, then trigger with a loud noise to test safety alerts.  

