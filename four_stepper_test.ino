// 4 Stepper Test
// 3 steppers on CNC Shield V3 (X, Y, Z)
// 4th stepper on SDA (DIR) and SCL (STEP)

// CNC Shield V3 pins
#define X_STEP 2
#define X_DIR  5
#define Y_STEP 3
#define Y_DIR  6
#define Z_STEP 4
#define Z_DIR  7
#define EN     8

// 4th stepper
#define A_STEP 21  // SCL
#define A_DIR  20  // SDA

void setup() {
  // CNC shield pins
  pinMode(X_STEP, OUTPUT);
  pinMode(X_DIR, OUTPUT);
  pinMode(Y_STEP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);
  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  pinMode(EN, OUTPUT);

  // 4th stepper
  pinMode(A_STEP, OUTPUT);
  pinMode(A_DIR, OUTPUT);

  // Enable all CNC shield drivers (active LOW)
  digitalWrite(EN, LOW);

  // Set all directions forward
  digitalWrite(X_DIR, HIGH);
  digitalWrite(Y_DIR, HIGH);
  digitalWrite(Z_DIR, HIGH);
  digitalWrite(A_DIR, HIGH);
}

void stepAll(int delayUs) {
  digitalWrite(X_STEP, HIGH);
  digitalWrite(Y_STEP, HIGH);
  digitalWrite(Z_STEP, HIGH);
  digitalWrite(A_STEP, HIGH);
  delayMicroseconds(delayUs);

  digitalWrite(X_STEP, LOW);
  digitalWrite(Y_STEP, LOW);
  digitalWrite(Z_STEP, LOW);
  digitalWrite(A_STEP, LOW);
  delayMicroseconds(delayUs);
}

void loop() {
  // Spin all 4 motors forward 200 steps
  digitalWrite(X_DIR, HIGH);
  digitalWrite(Y_DIR, HIGH);
  digitalWrite(Z_DIR, HIGH);
  digitalWrite(A_DIR, HIGH);

  for (int i = 0; i < 200; i++) {
    stepAll(500);
  }

  delay(500);

  // Spin all 4 motors reverse 200 steps
  digitalWrite(X_DIR, LOW);
  digitalWrite(Y_DIR, LOW);
  digitalWrite(Z_DIR, LOW);
  digitalWrite(A_DIR, LOW);

  for (int i = 0; i < 200; i++) {
    stepAll(500);
  }

  delay(500);
}
