# FitnessBand – ESP32-C3 Wearable Fitness Tracker

A lightweight, web-based fitness tracking system built around an ESP32-C3 microcontroller and an MPU6050 motion sensor. FitnessBand collects movement data and transmits it wirelessly to a browser-based dashboard using Bluetooth Low Energy (BLE).

## Live Demo

**[Open FitnessBand Dashboard](https://ayaanali03.github.io/fitness-tracker/)**

## Project Overview

FitnessBand is a compact wearable fitness tracker designed to monitor basic physical activity without requiring a display on the device.

The ESP32-C3 processes motion data from the MPU6050 sensor and sends structured JSON notifications over BLE. The web dashboard receives this data and displays it in a simple, responsive interface.

## Features

- Real-time step tracking
- Distance estimation
- Cadence monitoring
- Activity status display
- Battery status monitoring
- Wireless BLE communication
- Live JSON data monitoring
- Responsive web dashboard
- No backend or database required

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32-C3 | Main microcontroller and BLE communication |
| MPU6050 | Accelerometer and gyroscope |
| LiPo Battery | Portable power source |
| Charging Module | Battery charging and protection |
 
## Software and Technologies

- **C++ / Arduino:** ESP32 firmware development
- **HTML5:** Dashboard structure
- **CSS3:** Styling and responsive layout
- **JavaScript:** BLE communication and JSON processing
- **Web Bluetooth API:** Browser-to-device communication
- **GitHub Pages:** Static website hosting

## System Architecture

```text
       MPU6050 Sensor
              |
              v
         ESP32-C3
              |
       Motion Processing
              |
              v
       JSON over BLE
              |
              v
       Web Bluetooth API
              |
              v
      FitnessBand Dashboard
              |
              v
       Live Fitness Metrics
```

## Dashboard

The web dashboard provides a live interface for viewing data transmitted by the wearable device.

**Dashboard:** https://ayaanali03.github.io/fitness-tracker/

The dashboard includes:

- Connection status
- Step count
- Estimated distance
- Cadence
- Activity information
- Battery level
- Raw JSON notifications

## Getting Started

### 1. Open the Dashboard

Visit the [FitnessBand Dashboard](https://ayaanali03.github.io/fitness-tracker/) using a compatible browser.

### 2. Enable Bluetooth

Enable Bluetooth on your device and make sure the ESP32-C3 is powered on and advertising.

### 3. Configure BLE

Enter the BLE service UUID and notification characteristic UUID used by the ESP32-C3 firmware.

### 4. Connect

Select **Connect Band** and choose your FitnessBand device.

### 5. Monitor Activity

Once connected, the dashboard receives and displays live JSON data from the wearable.

## Browser Compatibility

The dashboard uses the Web Bluetooth API.

- Recommended: Google Chrome on Android
- Desktop: A compatible Chromium-based browser with Bluetooth support
- HTTPS is required for Web Bluetooth access.
- Browser and operating-system support may vary.

## Project Status

**Current development stage: Working Prototype**

| Component | Status |
|---|---|
| ESP32-C3 setup | Completed |
| MPU6050 communication | Working |
| Step detection | Implemented |
| BLE communication | Working |
| JSON data transmission | Working |
| Web dashboard | Deployed |
| Live dashboard integration | Ready for device testing |

## Future Improvements

- Activity history and session tracking
- Improved step-count accuracy
- More detailed activity classification
- Battery monitoring improvements
- Data export functionality
- Mobile-friendly dashboard enhancements

## Repository

**GitHub:** https://github.com/ayaanali03/fitness-tracker

**Live Dashboard:** https://ayaanali03.github.io/fitness-tracker/

---

*FitnessBand is a personal hardware and software development project exploring wearable technology, embedded systems, sensor-based activity tracking, and Bluetooth Low Energy communication.*
