// Pin assignments
const uint8_t BUTTON_PIN = 2;   // momentary pushbutton to GND (uses INPUT_PULLUP)
const uint8_t MOSFET_PIN = 3;   // IRLZ34N gate drive

// Timing (in milliseconds)
const uint32_t DELAY_MS = 5000; // 1.5 s before fire
const uint32_t PULSE_MS = 1000; // 1 s fire pulse

// State machine
enum State { IDLE, COUNTDOWN, PULSING, DONE };
State state = IDLE;

uint32_t startTime      = 0; // when COUNTDOWN began
uint32_t pulseStartTime = 0; // when PULSING began

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(MOSFET_PIN, OUTPUT);
  digitalWrite(MOSFET_PIN, LOW);
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  uint32_t now = millis();

  switch (state) {

    case IDLE:
      // On the very first press, start the countdown
      if (pressed) {
        startTime = now;
        state = COUNTDOWN;
      }
      break;

    case COUNTDOWN:
      // After 1.5 s, begin the pulse
      if (now - startTime >= DELAY_MS) {
        digitalWrite(MOSFET_PIN, HIGH);
        pulseStartTime = now;
        state = PULSING;
      }
      break;

    case PULSING:
      // Turn off after 1 s pulse, then go to DONE
      if (now - pulseStartTime >= PULSE_MS) {
        digitalWrite(MOSFET_PIN, LOW);
        state = DONE;
      }
      break;

    case DONE:
      // Do nothing more until a reset/power-cycle
      break;
  }
}
