# Rotating Table — 28BYJ-48 Showcase

This example provides a simple, modular Arduino sketch to control a rotating showcase table using a 28BYJ-48 stepper motor with a ULN2003 driver and four LEDs mounted on the top. The sketch runs in a non-blocking manner and allows you to configure rotation speed and display (pause) durations.

## Wiring
- ULN2003 IN1 -> D8
- ULN2003 IN2 -> D9
- ULN2003 IN3 -> D10
- ULN2003 IN4 -> D11
- LED1 -> D2 (position 0)
- LED2 -> D3 (position 1)
- LED3 -> D4 (position 2)
- LED4 -> D5 (position 3)
- ULN2003 VCC -> 5V, GND -> GND

Note: Make sure Arduino GND is common with the ULN2003 and the LED circuit. Pin assignments can be changed in `RotatingTable.ino`.

## Speed and Timings
- `targetRPM` — target speed in RPM (default 6.0)
- `rotateDurationMs` — rotation time in milliseconds
- `pauseDurationMs` — pause/display time in milliseconds
- `STEPS_PER_REV` — steps per full revolution; the default 4096 is typical for 28BYJ-48 but may vary by gearbox.

## Uploading
Use the Arduino IDE or `arduino-cli` to compile and upload the sketch. Select your board and COM port before uploading.

Example `arduino-cli` commands (adjust paths, board and COM port):

```bash
arduino-cli compile --fqbn arduino:avr:uno "C:/Users/emirh/OneDrive/Masaüstü/Project Hexcore/Arduino_Rotating_Table"
arduino-cli upload -p COM3 --fqbn arduino:avr:uno "C:/Users/emirh/OneDrive/Masaüstü/Project Hexcore/Arduino_Rotating_Table"
```

## Improvements and Extensions
- Add a push button for manual start/stop.
- Use a hall-effect or optical sensor to create a home/reference position for precise indexing.
- Customize LED effects depending on the product on display.

