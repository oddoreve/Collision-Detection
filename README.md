# Smart Distance Monitoring & Safety System (Arduino)

This project implements a smart distance monitoring and alert system using Arduino. It combines an ultrasonic sensor, IR remote control, LCD display, photoresistor-based lighting, and EEPROM memory to create a responsive and interactive safety mechanism.

---

## 🔧 Features

- 📏 Real-time distance measurement using an ultrasonic sensor  
- 📟 Distance display on a 16×2 LCD (cm or inches)
- 🔄 Unit switching (cm/in) via IR remote
- 💾 Persistent settings stored in EEPROM
- 🚨 Visual (LED) and audible (buzzer) warnings
- 🔒 Automatic system lock when object is too close
- 🌗 Ambient light-based LED brightness control
- ⚡ Interrupt-based ultrasonic echo handling for accurate timing

---

## 🧠 How It Works

### Ultrasonic Distance Measurement
- The TRIG pin sends a short pulse to the ultrasonic sensor.
- The ECHO pin is attached to an interrupt to measure pulse duration.
- Distance is calculated using time-of-flight equations.
- A weighted average filter smooths sudden distance changes.

###
