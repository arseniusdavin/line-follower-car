/*
 * Simple Line Follower for ESP32 and L298N
 * Uses two sensors: leftSensor and rightSensor.
 * Enable pins are set to HIGH for full speed (no PWM).
 *
 * Logic (Assuming 0 = Black, 1 = White):
 * - (0, 0) [Both on line]:    Move Forward
 * - (1, 0) [Left off line]:   Turn Right
 * - (0, 1) [Right off line]:  Turn Left
 * - (1, 1) [Both off line]:   Stop
 */

// === PIN DEFINITIONS ===

// Sensor Pins
#define leftSensor 13
#define rightSensor 34

// L298N Motor Driver Pins
#define motor1Pin1 27  // Left Motor In1
#define motor1Pin2 26  // Left Motor In2
#define motor2Pin1 33  // Right Motor In1
#define motor2Pin2 25  // Right Motor In2
#define enable1Pin 12  // Left Motor Enable
#define enable2Pin 32  // Right Motor Enable

const int freq = 15000;
const int pwmChannel1 = 0;
const int pwmChannel2 = 1;
const int resolution = 8;
int dutyCycle1 = 240;
int dutyCycle2 = 240;

//================================================================
//                 SETUP
//================================================================
void setup() {
  Serial.begin(115200);

  // Set pin modes for sensors
  pinMode(leftSensor, INPUT);
  pinMode(rightSensor, INPUT);

  // Set pin modes for L298N Motor Driver
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  pinMode(enable1Pin, OUTPUT);
  pinMode(enable2Pin, OUTPUT);

  // Ensure motors are off at the start
  digitalWrite(enable1Pin, LOW);
  digitalWrite(enable2Pin, LOW);

  ledcAttachChannel(enable1Pin, freq, resolution, pwmChannel1);
  ledcAttachChannel(enable2Pin, freq, resolution, pwmChannel2);


  Serial.println("Simple Line Follower Ready (1/3 Speed).");
}

//================================================================
//                 MAIN LOOP
//================================================================
void loop() {
  // Read sensor values
  // Assuming 0 = Black (line detected) and 1 = White (no line)
  int leftVal = digitalRead(leftSensor);
  int rightVal = digitalRead(rightSensor);
  Serial.print("Left: ");
  Serial.print(leftVal);
  Serial.print("  ||  ");
  Serial.print("Right: ");
  Serial.println(rightVal);

  // --- Line Following Logic ---

  if (leftVal == 1 && rightVal == 1) {
    // Case 1: Both sensors on the black line
    // Action: Move forward
    moveForward();
  } 
  else if (leftVal == 0 && rightVal == 1) {
    // Case 2: Left is off the line (white), Right is on the line (black)
    // Action: Turn right
    turnRight();
  } 
  else if (leftVal == 1 && rightVal == 0) {
    // Case 3: Left is on the line (black), Right is off the line (white)
    // Action: Turn left
    turnLeft();
  } 
  else if (leftVal == 0 && rightVal == 0) {
    // Case 4: Both sensors are off the line (white)
    // Action: Stop
    stopMotors();
  }

  delay(10); // Small delay
}

//================================================================
//                 MOTOR CONTROL FUNCTIONS
//================================================================

/**
 * @brief Moves both motors forward at full speed.
 */
void moveForward() {
  // Set direction for both motors to FORWARD
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);

  ledcWrite(enable1Pin, dutyCycle1);
  ledcWrite(enable2Pin, dutyCycle2);
}

/**
 * @brief Turns the robot left at full speed.
 * (Stops left motor, runs right motor)
 */
void turnLeft() {
  // Set direction for both motors to FORWARD
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);

  ledcWrite(enable1Pin, dutyCycle1);
  ledcWrite(enable2Pin, dutyCycle2);
}

/**
 * @brief Turns the robot right at full speed.
 * (Runs left motor, stops right motor)
 */
void turnRight() {
  // Set direction for both motors to FORWARD
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);

  ledcWrite(enable1Pin, dutyCycle1);
  ledcWrite(enable2Pin, dutyCycle2);
}

/**
 * @brief Stops both motors by disabling them.
 */
void stopMotors() {
  // Disable both motors
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
  ledcWrite(enable1Pin, 0);
  ledcWrite(enable2Pin, 0);
}