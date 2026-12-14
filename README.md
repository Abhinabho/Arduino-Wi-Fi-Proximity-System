# ESP8266 (Wemos D1 R1) Proximity Alert System
 
A proximity alert built on an Uno-shaped Wemos D1 R1 (ESP8266) board. An HC-SR04 ultrasonic sensor measures the distance of an object. As the object gets closer, more LEDs light up and the buzzer gets louder.
 
## How It Works
 
The sensor sends out an ultrasonic pulse and times the echo. The board converts that time into a distance in centimetres and switches the LEDs and buzzer on in three stages.
 
| Distance | LEDs ON | Buzzer volume |
|----------|---------|---------------|
| More than 30 cm | None | Off |
| 30 cm or less | LED 1 | Low |
| 15 cm or less | LED 1 + LED 2 | Medium |
| 10 cm or less | LED 1 + LED 2 + LED 3 | Maximum |
 
Buzzer volume is set with PWM (`analogWrite`). The sketch calls `analogWriteRange(255)` so values run from 0 to 255 as on an Arduino Uno:
 
| Level | PWM value (0-255) |
|-------|-------------------|
| Low | 30 |
| Medium | 120 |
| Maximum | 255 |
 
## Components
 
| Qty | Component |
|-----|-----------|
| 1 | Wemos D1 R1 (Uno-shaped ESP8266 board) |
| 1 | Breadboard |
| 1 | HC-SR04 ultrasonic sensor |
| 3 | LEDs |
| 3 | 220 Ω resistors (one per LED) |
| 1 | Active buzzer |
| 1 | 100 Ω resistor (for the buzzer) |
| 1 | 1 kΩ resistor (echo voltage divider) |
| 1 | 2 kΩ resistor (echo voltage divider) |
| - | Jumper wires |
 
## Wiring
 
| Component | Pin on component | Board pin (silkscreen) | GPIO used in code |
|-----------|------------------|------------------------|-------------------|
| LED 1 | Anode (+) via 220 Ω | D2 | 16 |
| LED 2 | Anode (+) via 220 Ω | D3 | 5 |
| LED 3 | Anode (+) via 220 Ω | D4 | 4 |
| Buzzer | + via 100 Ω | D6 | 12 |
| HC-SR04 | TRIG | D5 | 14 |
| HC-SR04 | ECHO via divider (see below) | D7 | 13 |
| HC-SR04 | VCC | 5V | - |
| HC-SR04 | GND | GND | - |
| LEDs 1-3 | Cathode (-) | GND rail | - |
| Buzzer | - | GND rail | - |
 
### Echo Voltage Divider
 
The HC-SR04 echo pin outputs 5V, but ESP8266 pins tolerate only 3.3V. Connecting it directly can damage the board. Build a divider on the echo line:
 
```
HC-SR04 ECHO ---[ 1 kΩ ]---+---> D7 (GPIO13)
                           |
                        [ 2 kΩ ]
                           |
                          GND
```
 
This brings the echo signal down to about 3.3V. Alternatively, use an HC-SR04P (3.3V version) and skip the divider.
 
### Notes
 
- The longer leg of an LED is the anode (+) and connects to the resistor. The shorter leg is the cathode (-) and connects to GND.
- Connect the board GND pin to the breadboard GND rail, and connect every component's ground to that rail.
- Use an **active** buzzer (it beeps when powered, with no tone signal needed). A passive buzzer needs different code.
- Pins D0 and D1 (serial and upload) and D8, D9 and D10 (GPIO0, 2, 15, which affect booting) are deliberately not used.
 
## Code Overview
 
The sketch is in `proximity_alert_d1_r1.ino`. It uses raw GPIO numbers, so it works with any board setting in the IDE.
 
| Function | Purpose |
|----------|---------|
| `setup()` | Sets each pin as input or output, sets the PWM range to 0-255 and starts the Serial Monitor at 115200 baud |
| `readDistanceCm()` | Triggers the sensor, times the echo and returns the distance in cm (returns 999 if nothing is detected) |
| `setLeds(count)` | Turns on 0 to 3 LEDs depending on the stage |
| `setBuzzer(volume)` | Sets buzzer loudness using PWM |
| `loop()` | Reads the distance every 100 ms and picks the correct stage |
 
### Adjustable Settings
 
These constants are at the top of the sketch and can be changed:
 
```cpp
const int FAR_LIMIT    = 30;   // Stage 1 distance (cm)
const int MEDIUM_LIMIT = 15;   // Stage 2 distance (cm)
const int NEAR_LIMIT   = 10;   // Stage 3 distance (cm)
 
const int VOL_LOW    = 30;     // Low volume
const int VOL_MEDIUM = 120;    // Medium volume
const int VOL_MAX    = 255;    // Maximum volume
```
 
## Getting Started
 
1. Build the circuit using the wiring table above, including the echo voltage divider.
2. Install the ESP8266 board package in the [Arduino IDE](https://www.arduino.cc/en/software) (Boards Manager, search for "esp8266").
3. Open `proximity_alert_d1_r1.ino`.
4. Select **Tools > Board > WeMos D1 R1** (or **LOLIN(WEMOS) D1 R2 & mini** for an R2) and choose the correct port.
5. If your board has DIP switches, check the board documentation for the correct settings before uploading.
6. Click **Upload**.
7. Open **Tools > Serial Monitor** at **115200 baud** to see live distance readings.
8. Move your hand or an object toward the sensor and watch the LEDs and buzzer respond.
 
## Troubleshooting
 
| Problem | Likely cause and fix |
|---------|----------------------|
| Upload fails | Check the port, board selection and DIP switch settings |
| LEDs never light | Check LED direction (long leg to resistor) and the GND connection |
| Distance always shows 999 | Check the TRIG and ECHO wires, the divider, and that the sensor has 5V power |
| Garbled text in Serial Monitor | Set the baud rate to 115200 |
| Buzzer volume does not change much | PWM only gives a rough volume change on active buzzers; this is normal |
| Readings jump around | Point the sensor at a flat surface and keep the wiring firm |
| Pin labels do not match | Trust the GPIO numbers in the code and find those pins on your board |
 
## Limitations
 
- The HC-SR04 works best between about 2 cm and 400 cm and may give unstable readings on soft or angled surfaces.
- Volume control through PWM is approximate and depends on the buzzer used.
- ESP8266 GPIO pins supply limited current, so use an active buzzer with the 100 Ω resistor (or drive it through a transistor if it is too quiet).
 
## License
 
Free to use and modify for learning and personal projects.
 
