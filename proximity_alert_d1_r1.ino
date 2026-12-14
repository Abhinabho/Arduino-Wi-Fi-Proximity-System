/*
  Proximity Alert System - Wemos D1 R1 / R2 (Uno-shaped ESP8266 board)
  --------------------------------------------------------------------
  Components : HC-SR04 ultrasonic sensor, 3 LEDs, 1 active buzzer
  Behaviour  :
    <= 30 cm  -> LED 1 ON,              buzzer LOW volume
    <= 15 cm  -> LED 1 + LED 2 ON,      buzzer MEDIUM volume
    <= 10 cm  -> LED 1 + LED 2 + LED 3, buzzer MAX volume
    > 30 cm   -> everything OFF

  Board setting in Arduino IDE: "WeMos D1 R1" (or "LOLIN(WEMOS) D1 R2 & mini" for the R2)
  The code uses raw GPIO numbers, so it works with either board setting.

  Pin connections (silkscreen label -> GPIO), must match the wiring diagram:
    LED 1 (+)    -> D2  = GPIO16 (through 220 ohm resistor)
    LED 2 (+)    -> D3  = GPIO5  (through 220 ohm resistor)
    LED 3 (+)    -> D4  = GPIO4  (through 220 ohm resistor)
    Buzzer (+)   -> D6  = GPIO12 (through 100 ohm resistor)
    HC-SR04 TRIG -> D5  = GPIO14
    HC-SR04 ECHO -> D7  = GPIO13 THROUGH A VOLTAGE DIVIDER (1k + 2k ohm)
                    because ECHO outputs 5V and ESP8266 pins are 3.3V only
    HC-SR04 VCC  -> 5V
    HC-SR04 GND, all LED cathodes (-), buzzer (-) -> GND
*/

// ---------- Pin definitions (GPIO numbers) ----------
const int TRIG_PIN   = 14;  // D5: Trigger pin sends the ultrasonic pulse
const int ECHO_PIN   = 13;  // D7: Echo pin receives the reflected pulse (via voltage divider)
const int LED1_PIN   = 16;  // D2: First LED (turns on at 30 cm)
const int LED2_PIN   = 5;   // D3: Second LED (turns on at 15 cm)
const int LED3_PIN   = 4;   // D4: Third LED (turns on at 10 cm)
const int BUZZER_PIN = 12;  // D6: Buzzer, driven with software PWM for volume control

// ---------- Distance thresholds (in cm) ----------
const int FAR_LIMIT    = 30;  // Stage 1 distance
const int MEDIUM_LIMIT = 15;  // Stage 2 distance
const int NEAR_LIMIT   = 10;  // Stage 3 distance

// ---------- Buzzer volume levels (PWM duty, 0-255) ----------
const int VOL_LOW    = 30;    // Low volume
const int VOL_MEDIUM = 120;   // Medium volume
const int VOL_MAX    = 255;   // Maximum volume

// Runs once when the board powers up or resets
void setup() {
  pinMode(TRIG_PIN, OUTPUT);    // Trigger sends signals out, so it is an OUTPUT
  pinMode(ECHO_PIN, INPUT);     // Echo reads signals back, so it is an INPUT
  pinMode(LED1_PIN, OUTPUT);    // LED 1 is driven by the board
  pinMode(LED2_PIN, OUTPUT);    // LED 2 is driven by the board
  pinMode(LED3_PIN, OUTPUT);    // LED 3 is driven by the board
  pinMode(BUZZER_PIN, OUTPUT);  // Buzzer is driven by the board

  analogWriteRange(255);        // ESP8266 PWM defaults to 0-1023; set it to 0-255 like an Arduino Uno

  Serial.begin(115200);         // Start serial communication (ESP8266 commonly uses 115200 baud)
}

// Measures the distance to the nearest object and returns it in centimetres
long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);   // Make sure the trigger line starts LOW
  delayMicroseconds(2);          // Short settle time for a clean pulse

  digitalWrite(TRIG_PIN, HIGH);  // Start the 10 microsecond trigger pulse
  delayMicroseconds(10);         // Keep it HIGH for 10 us as the HC-SR04 requires
  digitalWrite(TRIG_PIN, LOW);   // End the trigger pulse; sensor now sends 8 ultrasonic bursts

  // Measure how long the ECHO pin stays HIGH (in microseconds); timeout after 30 ms (no object)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {           // 0 means no echo was received (nothing in range)
    return 999;                  // Return a large number so all outputs stay OFF
  }

  // Sound travels ~0.034 cm per microsecond; divide by 2 because the pulse goes there and back
  return duration * 0.034 / 2;
}

// Turns the LEDs on/off based on how many are needed (0 to 3)
void setLeds(int count) {
  digitalWrite(LED1_PIN, count >= 1 ? HIGH : LOW);  // LED 1 on if at least 1 stage is active
  digitalWrite(LED2_PIN, count >= 2 ? HIGH : LOW);  // LED 2 on if at least 2 stages are active
  digitalWrite(LED3_PIN, count >= 3 ? HIGH : LOW);  // LED 3 on only if all 3 stages are active
}

// Sets the buzzer loudness using PWM (0 = silent, 255 = loudest)
void setBuzzer(int volume) {
  analogWrite(BUZZER_PIN, volume);  // Higher duty cycle = more power to the buzzer = louder sound
}

// Runs again and again after setup()
void loop() {
  long distance = readDistanceCm();  // Get the current distance reading

  // Print the distance so you can debug/calibrate in the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= NEAR_LIMIT) {
    // Object is 10 cm or closer: all 3 LEDs on, buzzer at maximum volume
    setLeds(3);
    setBuzzer(VOL_MAX);
  }
  else if (distance <= MEDIUM_LIMIT) {
    // Object is within 15 cm: 2 LEDs on, buzzer at medium volume
    setLeds(2);
    setBuzzer(VOL_MEDIUM);
  }
  else if (distance <= FAR_LIMIT) {
    // Object is within 30 cm: 1 LED on, buzzer at low volume
    setLeds(1);
    setBuzzer(VOL_LOW);
  }
  else {
    // Nothing nearby: all LEDs off and buzzer silent
    setLeds(0);
    setBuzzer(0);
  }

  delay(100);  // Wait 100 ms between readings (also lets the ESP8266 background tasks run)
}
