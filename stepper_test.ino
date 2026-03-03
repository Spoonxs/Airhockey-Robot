/*
 * 28BYJ-48 Stepper Test
 * 
 * Commands:
 *   F - Forward (one revolution)
 *   R - Reverse (one revolution)
 *   + - Speed up
 *   - - Slow down
 *   S - Stop
 *   ? - Help
 */

#define IN1 4
#define IN2 5
#define IN3 14
#define IN4 15

#define STEPS_PER_REV 2048  // Full revolution for 28BYJ-48

int stepDelay = 2;  // ms between steps (lower = faster)
int currentStep = 0;

// Full-step sequence
const int stepSequence[4][4] = {
  {1, 0, 0, 1},
  {1, 0, 1, 0},
  {0, 1, 1, 0},
  {0, 1, 0, 1}
};

void setup() {
  Serial.begin(115200);
  delay(500);
  
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  stopMotor();
  printHelp();
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = toupper(Serial.read());
    
    switch (cmd) {
      case 'F':
        Serial.println("Forward");
        runSteps(STEPS_PER_REV, true);
        Serial.println("Done");
        break;
        
      case 'R':
        Serial.println("Reverse");
        runSteps(STEPS_PER_REV, false);
        Serial.println("Done");
        break;
        
      case '+':
        stepDelay = max(1, stepDelay - 1);
        Serial.print("Delay: ");
        Serial.print(stepDelay);
        Serial.println("ms");
        break;
        
      case '-':
        stepDelay = min(10, stepDelay + 1);
        Serial.print("Delay: ");
        Serial.print(stepDelay);
        Serial.println("ms");
        break;
        
      case 'S':
        stopMotor();
        Serial.println("Stopped");
        break;
        
      case '?':
        printHelp();
        break;
    }
  }
}

void runSteps(int steps, bool forward) {
  for (int i = 0; i < steps; i++) {
    if (forward) {
      currentStep = (currentStep + 1) % 4;
    } else {
      currentStep = (currentStep + 3) % 4;  // +3 is same as -1 mod 4
    }
    
    digitalWrite(IN1, stepSequence[currentStep][0]);
    digitalWrite(IN2, stepSequence[currentStep][1]);
    digitalWrite(IN3, stepSequence[currentStep][2]);
    digitalWrite(IN4, stepSequence[currentStep][3]);
    
    delay(stepDelay);
  }
  stopMotor();
}

void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void printHelp() {
  Serial.println("\n=== 28BYJ-48 Test ===");
  Serial.println("F - Forward 1 rev");
  Serial.println("R - Reverse 1 rev");
  Serial.println("+ - Faster");
  Serial.println("- - Slower");
  Serial.println("S - Stop");
  Serial.print("Delay: ");
  Serial.print(stepDelay);
  Serial.println("ms");
  Serial.println("Ready!\n");
}
