# Motion Detector — 1-motion-detector

This project is a minimal motion detector built around a PIR sensor and an Arduino-compatible board. When motion is detected the sketch turns on an LED and a buzzer and prints diagnostics to the serial monitor.

Files
- `1-motion-detector.ino` — Arduino sketch used by this project. It contains pin mapping, tests at startup, and runtime behavior.

Overview (from the sketch)
- PIR sensor output is read on digital pin D2.
- An LED is driven from digital pin D7.
- A buzzer is driven from digital pin D8.
- Serial diagnostics are printed at 9600 baud.

Components
- Arduino UNO (or compatible) — any 5V Arduino will work.
- PIR motion sensor (e.g., HC-SR501 / HC-SR505). Typical pins: VCC, GND, OUT.
- LED (any color)
- 220 Ω resistor (for the LED)
- Buzzer (active buzzer recommended) or a small passive buzzer + transistor driver
- Breadboard and jumper wires
- USB cable for programming and serial monitor

Pin mapping (sketch defaults)
- PIR OUT -> digital pin 2 (named `pirPin`)
- LED (through resistor) -> digital pin 7 (named `ledPin`)
- Buzzer -> digital pin 8 (named `buzzerPin`)
- PIR VCC -> 5V
- PIR GND -> GND
- Arduino GND -> common ground (all components)

Breadboard wiring step-by-step
1. Place the Arduino near the breadboard and connect its GND to the breadboard ground rail and 5V to the power rail.
2. PIR sensor:
   - Connect the PIR sensor VCC pin to the Arduino 5V rail.
   - Connect the PIR sensor GND to the Arduino GND rail.
   - Connect the PIR sensor OUT pin to Arduino digital pin D2.
3. LED:
   - Place the LED on the breadboard. Connect the LED's long leg (anode) to one end of a 220 Ω resistor.
   - Connect the other end of the resistor to Arduino digital pin D7.
   - Connect the LED's short leg (cathode) to the breadboard ground rail.
4. Buzzer:
   - For an active buzzer: connect the buzzer + (positive) to Arduino digital pin D8 and buzzer - (negative) to GND.
   - For a passive buzzer or higher-current buzzer: use an NPN transistor or MOSFET as a low-side switch. Connect the buzzer between +5V and the transistor collector/drain; connect the transistor emitter/source to GND; drive the transistor base/gate from D8 (with a base resistor for NPN) and add a flyback diode if needed for inductive loads.
5. Ensure all grounds are common (Arduino GND, PIR GND, buzzer GND, breadboard ground).

Upload and test
1. Open `1-motion-detector.ino` in the Arduino IDE.
2. Select the correct board and COM/serial port.
3. Upload the sketch to the board.
4. Open the Serial Monitor at 9600 baud to see startup diagnostics and runtime messages.
5. Wait for the PIR sensor warm-up (the sketch uses a short 3s warm-up for convenience; for real deployment use 30s warm-up by changing the delay as commented in the code).
6. Move in front of the PIR sensor — the sketch will set D7 HIGH (LED on) and D8 HIGH (buzzer on) and print “Motion detected! ALARM ON”.

Troubleshooting
- No output on serial monitor: check USB connection and that the correct baud rate (9600) and COM port are selected.
- PIR always reads HIGH or always LOW: check PIR VCC and GND connections. Make sure the PIR's sensitivity/time jumpers (if present) are set as desired. Also allow the warm-up time after power-up (30s recommended).
- LED doesn't light: check LED polarity, resistor wiring, and that D7 is connected. Test the LED + resistor connected to 5V briefly to confirm it works.
- Buzzer doesn't sound: check buzzer type. If it's a passive buzzer you may need to use the tone() function and a transistor to drive it. If using a high current active buzzer, use a transistor driver instead of connecting directly to the pin.

Tips & safety
- Use a current-limiting resistor for the LED (220 Ω recommended).
- Avoid drawing more than ~20–40 mA from an Arduino digital pin — use a transistor driver or relay for larger loads.
- If you add a camera or alarm module, isolate power correctly and consider using a separate power supply for high-current devices.

Next steps / improvements
- Add adjustable sensitivity and timeout options (if your PIR supports them) and expose them in the sketch.
- Add a debounce/hold-off to avoid repeated alarms.
- Add data logging (e.g., log events to an SD card or send notifications over Wi-Fi).
