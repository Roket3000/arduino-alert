# Arduino Smart Security Alert System

A motion-based security alert system using a PIR sensor to detect movement and trigger an audible/visual alarm. Includes an arm/disarm button so the system can be toggled on and off.

## Features

- **Motion detection** using a PIR (Passive Infrared) sensor
- **Buzzer + LED alert** when motion is detected while armed
- **Arm/Disarm button** to enable or disable detection on demand
- **Status LED** shows whether the system is currently armed
- Handles PIR sensor warm-up time automatically on startup

## Hardware Used

| Component        | Purpose                          |
|--------------------|-----------------------------------|
| Arduino Uno/Nano   | Microcontroller                   |
| PIR Motion Sensor  | Detects movement                  |
| Buzzer             | Audible alarm                     |
| Alert LED          | Visual alarm indicator            |
| Status LED         | Shows armed/disarmed state         |
| Push Button/Switch | Arms or disarms the system         |

## Wiring

| Component      | Arduino Pin |
|------------------|-------------|
| PIR OUT           | D2          |
| Buzzer            | D8          |
| Alert LED         | D7          |
| Status LED        | D6          |
| Arm/Disarm Button | D4 (internal pull-up) |

## How It Works

1. On power-up, the system waits ~30 seconds for the PIR sensor to stabilize (normal for PIR sensors).
2. Once armed, if the PIR sensor detects motion, the buzzer sounds and the alert LED flashes for a few seconds.
3. Pressing the arm/disarm button toggles the system on/off; the status LED reflects the current state.

## Project Structure

```
arduino-security-alert/
├── src/
│   └── security_alert.ino   # Main Arduino sketch
├── docs/                    # Circuit diagrams / notes
├── images/                  # Photos of the setup
└── README.md
```

## Getting Started

1. Open `src/security_alert.ino` in the Arduino IDE.
2. Wire up components as described above.
3. Upload the sketch. Wait for the warm-up period before testing.
4. Press the arm/disarm button to toggle detection.

## Future Improvements

- Add a keypad for PIN-based disarming
- Send alerts to a phone via WiFi/ESP8266 or a buzzer + SMS module
- Log motion events with timestamps

## Author

Rohit
