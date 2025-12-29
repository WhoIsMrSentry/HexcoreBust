/*
  Modular 28BYJ-48 rotating showcase table example

  - Controlled by 28BYJ-48 stepper motor via ULN2003 driver
  - Four top-mounted LEDs for indication (4 position mapping & effects)
  - Configurable speed and display (pause) durations
  - Uses an 8-step half-step sequence for smoother motion

  Pin assignments can be changed via the constants below if needed.
*/

// NOTE: previous commits included bilingual comment edits.

// --- Settings (easily configurable) ----------------
// Edit the following constants to match your setup
const int STEP_PINS[4] = {8, 9, 10, 11}; // IN1, IN2, IN3, IN4 -> ULN2003
const int LED_PINS[4]  = {2, 3, 4, 5};   // Üstteki 4 LED
const long STEPS_PER_REV = 4096;         // 28BYJ-48 için tipik (dişli kutusuna göre değişebilir)

float targetRPM = 6.0;                   // Döner tabla hızı (RPM)
unsigned long rotateDurationMs = 15000;  // Döndürme süresi (ms)
unsigned long pauseDurationMs = 8000;    // Durdurma / sergileme süresi (ms)

// --- Stepper class (simple, non-blocking) ---------------
// Simple non-blocking stepper control class for 28BYJ-48
class Stepper28BYJ {
  public:
    Stepper28BYJ(const int pins[4], long stepsPerRev = 4096) {
      for (int i=0;i<4;i++) this->pins[i] = pins[i];
      this->stepsPerRev = stepsPerRev;
      rpm = 0.0;
      stepIndex = 0;
      lastStepMicros = micros();
      for (int i=0;i<4;i++) pinMode(this->pins[i], OUTPUT);
    }

    // Set rotation speed in RPM (0 => stop)
    void setRPM(float r) {
      rpm = r;
      if (rpm <= 0.0) stepIntervalMicros = 0;
      else stepIntervalMicros = (unsigned long)((60.0 * 1000000.0) / ( (float)stepsPerRev * rpm ));
    }

    // Call update() frequently; it issues the next step when due
    void update() {
      if (stepIntervalMicros == 0) return;
      unsigned long now = micros();
      if ( (now - lastStepMicros) >= stepIntervalMicros) {
        lastStepMicros = now;
        stepIndex = (stepIndex + 1) % stepsPerRev;
        // 8-step alt-döngü için index8
        uint8_t pattern = seq[ stepIndex % 8 ];
        outputPattern(pattern);
      }
    }

    long getStepIndex() { return stepIndex; }
    long getStepsPerRev() { return stepsPerRev; }

  private:
    int pins[4];
    long stepsPerRev;
    volatile long stepIndex;
    float rpm;
    unsigned long stepIntervalMicros;
    unsigned long lastStepMicros;
    // 8-step half-step sequence (each bit corresponds to a pin)
    const uint8_t seq[8] = { 0b0001, 0b0011, 0b0010, 0b0110, 0b0100, 0b1100, 0b1000, 0b1001 };

    void outputPattern(uint8_t p) {
      for (int i=0;i<4;i++) {
        digitalWrite(pins[i], (p & (1<<i)) ? HIGH : LOW);
      }
    }
};

// --- LED controller class ----------------------------------
// Simple controller for 4 LEDs: rotate effect, position indicator, pulsing
class LEDController {
  public:
    LEDController(const int pins[4]) {
      for (int i=0;i<4;i++) this->pins[i] = pins[i];
      for (int i=0;i<4;i++) pinMode(this->pins[i], OUTPUT);
    }

    void allOff(){ for (int i=0;i<4;i++) digitalWrite(pins[i], LOW); }
    void allOn(){ for (int i=0;i<4;i++) digitalWrite(pins[i], HIGH); }

    // Kuyruk efekti döndürme sırasında
    void rotateEffect(unsigned long t) {
      // Running tail effect while rotating (advance LED every 150ms)
      int idx = (t / 150) % 4; // 150ms per LED
      for (int i=0;i<4;i++) digitalWrite(pins[i], i==idx ? HIGH : LOW);
    }

    // Ürünün önüne geldiğinde hangi LED yakılacağını belirle (4 konum)
    void showPosition(int pos) {
      pos = pos % 4;
      for (int i=0;i<4;i++) digitalWrite(pins[i], i==pos ? HIGH : LOW);
    }

    // Subtle pulsing of LEDs during pause/display period
    void pulseAll(unsigned long t) {
      int level = ( (t/300) % 2 );
      if (level) allOn(); else allOff();
    }

  private:
    int pins[4];
};

// --- Global objects -------------------------------------
// Global objects: stepper and LED controller
Stepper28BYJ stepper(STEP_PINS, STEPS_PER_REV);
LEDController leds(LED_PINS);

// Simple state machine: ROTATING => spin, PAUSED => display product
enum State { ROTATING, PAUSED } state = ROTATING;
unsigned long stateChangeTs = 0;

void setup() {
  Serial.begin(115200);
  stepper.setRPM(targetRPM);
  state = ROTATING;
  stateChangeTs = millis();
  leds.allOff();
  Serial.println("Rotating table başlatıldı");
}

void loop() {
  // Call update functions; code runs non-blocking
  stepper.update();

  unsigned long now = millis();
  if (state == ROTATING) {
    // Apply LED effect while rotating
    leds.rotateEffect(now);
    if (now - stateChangeTs >= rotateDurationMs) {
      state = PAUSED;
      stateChangeTs = now;
      stepper.setRPM(0.0); // durdur
      leds.allOn(); // initially turn all LEDs on
      Serial.println("PAUSED: product on display");
    }
  } else { // PAUSED
    // Pulse LEDs during pause
    leds.pulseAll(now);

    if (now - stateChangeTs >= pauseDurationMs) {
      // return to rotating mode
      state = ROTATING;
      stateChangeTs = now;
      stepper.setRPM(targetRPM);
      leds.allOff();
      Serial.println("ROTATING: resuming rotation");
    }
  }


// Optional helper: determine which quarter-position we are at from step index
void showQuarterLED(){
  long idx = stepper.getStepIndex();
  long spr = stepper.getStepsPerRev();
  int quarter = (int)((idx * 4) / spr) % 4;
  leds.showPosition(quarter);
}
