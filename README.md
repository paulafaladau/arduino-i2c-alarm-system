# Arduino I2C Alarm System

Arduino-based alarm system using I2C communication between an Arduino Uno (master) and an Arduino Mega (slave).

## Features
- PIN-based arming and disarming
- Backup PIN mode
- Hint generation
- LCD display
- Buzzer alarm
- I2C communication between two boards

## Files
- `arduino_mega_pin_sender.ino` - I2C slave, sends the PIN
- `arduino_uno_alarm_controller.ino` - I2C master, controls the alarm logic
- `DOCUMENTATION.docx` - project documentation
