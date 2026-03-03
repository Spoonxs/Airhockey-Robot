// 4 Stepper Test - ESP32 WROOM DA
// Tests each stepper individually then all together

// Stepper 1 (Left side)
#define S1_STEP 27
#define S1_DIR  12
#define S1_EN   26

// Stepper 2 (Left side)
#define S2_STEP 33
#define S2_DIR  32
#define S2_EN   13

// Stepper 3 (Right side)
#define S3_STEP 22
#define S3_DIR  21
#define S3_EN   19

// Stepper 4 (Right side)
#define S4_STEP 18
#define S4_DIR  5
#define S4_EN   4

int stepPins[] = {S1_STEP, S2_STEP, S3_STEP, S4_STEP};
int dirPins[]  = {S1_DIR, S2_DIR, S3_DIR, S4_DIR};
int enPins[]   = {S1_EN, S2_EN, S3_EN, S4_EN};

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(stepPins[i], OUTPUT);
    pinMode(dirPins[i], OUTPUT);
    pinMode(enPins[i], OUTPUT);
    digitalWrite(enPins[i], HIGH); // all disabled at start
  }

  delay(1000);
  Serial.println("=== 4 Stepper Test ===");
}

void enableMotor(int motor) {
  digitalWrite(enPins[motor], LOW);
}

void disableMotor(int motor) {
  digitalWrite(enPins[motor], HIGH);
}

void enableAll() {
  for (int i = 0; i < 4; i++) enableMotor(i);
}

void disableAll() {
  for (int i = 0; i < 4; i++) disableMotor(i);
}

void stepMotor(int motor, int steps, bool forward, int delayUs) {
  digitalWrite(dirPins[motor], forward ? HIGH : LOW);
  for (int i = 0; i < steps; i++) {
    digitalWrite(stepPins[motor], HIGH);
    delayMicroseconds(delayUs);
    digitalWrite(stepPins[motor], LOW);
    delayMicroseconds(delayUs);
  }
}

void stepAll(int steps, bool forward, int delayUs) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(dirPins[i], forward ? HIGH : LOW);
  }
  for (int s = 0; s < steps; s++) {
    for (int i = 0; i < 4; i++) digitalWrite(stepPins[i], HIGH);
    delayMicroseconds(delayUs);
    for (int i = 0; i < 4; i++) digitalWrite(stepPins[i], LOW);
    delayMicroseconds(delayUs);
  }
}

void loop() {
  // --- Test each motor individually ---
  for (int i = 0; i < 4; i++) {
    Serial.print("Testing Stepper ");
    Serial.print(i + 1);
    Serial.println(" - Forward");
    enableMotor(i);
    stepMotor(i, 200, true, 500);
    delay(300);

    Serial.print("Testing Stepper ");
    Serial.print(i + 1);
    Serial.println(" - Reverse");
    stepMotor(i, 200, false, 500);
    disableMotor(i);
    delay(500);
  }

  // --- Test all 4 together ---
  Serial.println("All 4 - Forward");
  enableAll();
  stepAll(400, true, 500);
  delay(300);

  Serial.println("All 4 - Reverse");
  stepAll(400, false, 500);
  disableAll();
  delay(2000);
}
