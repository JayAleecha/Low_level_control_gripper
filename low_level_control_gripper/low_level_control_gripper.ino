#define frontLimit 25 // limit switch front
#define backLimit  33 // limit switch back

#define RPWM 26   // BTS7960 RPWM
#define LPWM 32   // BTS7960 LPWM

#define linearMotor 27 // linear motor

// ---------- PWM config ----------
#define PWM_FREQ  20000
#define PWM_RES   8
// --------------------------------

int limitState[2];  // [0]=front, [1]=back

int motorDir = 0;    // 1=forward, -1=backward, 0=stop
int motorSpeed = 255;  // 0-255

int state = 0;        // 0=forward, 1=backward

// ===== Function: Read Limit Switch =====
void readLimitSwitch(int result[2]) {
  result[0] = digitalRead(frontLimit);
  result[1] = digitalRead(backLimit);
}

// ===== Function: Control BTS7960 =====
// dir:  1 = forward, -1 = backward, 0 = stop
// speed: 0-255
void motorControl(int dir, int speed) {
  speed = constrain(speed, 0, 255);

  if (dir == 1) {          // Forward
    ledcWrite(RPWM, speed);
    ledcWrite(LPWM, 0);
  }
  else if (dir == -1) {   // Backward
    ledcWrite(RPWM, 0);
    ledcWrite(LPWM, speed);
  }
  else {                  // Stop
    ledcWrite(RPWM, 0);
    ledcWrite(LPWM, 0);
  }
}
// =====================================

void setup() {
  Serial.begin(115200);
  Serial.println("=== BTS7960 Motor Test ===");
  Serial.println("f=forward | b=backward | s=stop | 0-9=speed");

  pinMode(frontLimit, INPUT_PULLUP);
  pinMode(backLimit, INPUT_PULLUP);

  pinMode(linearMotor, OUTPUT);

  // ✅ NEW LEDC API
  ledcAttach(RPWM, PWM_FREQ, PWM_RES);
  ledcAttach(LPWM, PWM_FREQ, PWM_RES);

  motorControl(0, 0);
}

void loop() {
  //   if (Serial.available()) {
  //   char cmd = Serial.read();

  //   if (cmd == 'w') { 
  //     motorDir = 1; 
  //     motorSpeed = 255;
  //   } else if (cmd == 's') { 
  //     motorDir = -1; 
  //     motorSpeed = 255;
  //   } else if (cmd == '0') { 
  //     motorDir = 0; 
  //     motorSpeed = 0;
  //   }
    
  //   motorControl(motorDir, motorSpeed);

  //   Serial.print("DIR: ");
  //   Serial.print(motorDir);
  //   Serial.print(" | SPEED: ");
  //   Serial.println(motorSpeed);
  // }

  // readLimitSwitch(limitState);

  // Serial.print("frontLimit: ");
  // Serial.print(limitState[0]);
  // Serial.print(" | backLimit: ");
  // Serial.println(limitState[1]);

  // delay(500);

  // ===== Keyboard input =====
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'w') {
      state = 1;
      Serial.println("STATE = 1 (BACKWARD)");
    }
    else if (cmd == 's') {
      state = 0;
      Serial.println("STATE = 0 (FORWARD)");
    }
  }

  // ===== Read limit =====
  readLimitSwitch(limitState);
  bool frontHit = (limitState[0] == LOW);
  bool backHit  = (limitState[1] == LOW);

  // ===== State Machine =====
  switch (state) {

    case 0: // -------- Forward --------
      if (frontHit) {
        motorControl(0, 0);   // stop
      } else {
        motorControl(1, motorSpeed);
      }
      digitalWrite(linearMotor, LOW);
      break;

    case 1: // -------- Backward --------
      if (backHit) {
        motorControl(0, 0);   // stop
      } else {
        motorControl(-1, motorSpeed);
      }
      digitalWrite(linearMotor, HIGH);
      break;
  }

  delay(20);
}


