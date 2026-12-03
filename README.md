# -Anti-drowsiness-driver-glasses
Wearable Arduino IR eye-blink monitoring glasses with multi-stage buzzer/LED alerts and vibration feedback to prevent driver microsleep.
# Anti-Drowsiness Driver Eye-Blink Alarm Glasses 

A wearable Arduino safety system mounted on eyeglass frames that monitors eyelid closure via an infrared (IR) reflective sensor and triggers graduated visual, haptic, and audio alerts to prevent microsleep accidents.

## Hardware & Pinout
- **Microcontroller:** Arduino Nano / Uno (ATmega328P)
- **Sensor:** IR Reflective Eye-Blink Sensor (`D2`)
- **Alerts:** Yellow Warning LED (`D4`), Red Danger LED (`D5`), Piezo Buzzer (`D6`), Coin Vibration Motor (`D7`)
- **Power:** 5V / 3.7V boosted LiPo battery pack

## Engineering Features
1. **Blink Filtering:** Ignores normal blinks (`< 450 ms`) using non-blocking `millis()` timing.
2. **Two-Stage Escalation:** Triggers Yellow LED + temple vibration at `1.2s` closure, and switches to Red LED + continuous vibration + alternating dual-tone buzzer at `2.0s`.
3. **Fatigue Episode Tracker:** Logs repeated microsleep events within a 2-minute rolling window and flags a rest warning after 3 episodes.

