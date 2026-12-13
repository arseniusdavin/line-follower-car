/*
 * Simple Line Follower for Arduino Uno and L298N
 * * Logic (Based on your ESP32 code):
 * - (1, 1): Move Forward (Line is likely between sensors)
 * - (0, 1): Turn Right
 * - (1, 0): Turn Left
 * - (0, 0): Stop
 */

// === PIN DEFINITIONS FOR ARDUINO UNO ===

// Sensor Pins
#define leftSensor 2
#define rightSensor 3

// L298N Motor Driver Pins
// Note: Enable pins must be on PWM pins (3, 5, 6, 9, 10, or 11 on Uno)
#define motor1Pin1 4   // Left Motor In1
#define motor1Pin2 5   // Left Motor In2
#define motor2Pin1 6   // Right Motor In1
#define motor2Pin2 7   // Right Motor In2
#define enable1Pin 9   // Left Motor Enable (PWM)
#define enable2Pin 10  // Right Motor Enable (PWM)

// PWM Speed Control (0 - 255)
// Adjusted slightly for Arduino 8-bit PWM
int leftSpeed = 240; // Left Motor Speed
int rightSpeed = 240; // Right Motor Speed

//================================================================
//                 SETUP
//================================================================
void setup() {
  Serial.begin(9600); // Standard baud rate for Arduino Uno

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
  stopMotors();

  Serial.println("Line Follower Ready.");
}

//================================================================
//                 MAIN LOOP
//================================================================
void loop() {
  // Read sensor values
  int leftVal = digitalRead(leftSensor);
  int rightVal = digitalRead(rightSensor);
  Serial.print("Left Sensor: ");
  Serial.print(leftVal);
  Serial.print(" || ");
  Serial.print("Right Sensor: ");
  Serial.println(rightVal);
  
  // Debugging
  // Serial.print("Left: ");
  // Serial.print(leftVal);
  // Serial.print("  ||  ");
  // Serial.print("Right: ");
  // Serial.println(rightVal);

  // --- Line Following Logic (Preserved from your Code) ---

  if (leftVal == 1 && rightVal == 1) {
    // Case 1: Both sensors see White (Surface) -> Move Forward
    moveForward();
  } 
  else if (leftVal == 0 && rightVal == 1) {
    // Case 2: Left sees Black (Line) -> Turn Right
    // Note: Usually if Left sees line, you turn Left to correct. 
    // If your robot turns the wrong way, swap turnRight() and turnLeft() calls here.
    turnRight();
  } 
  else if (leftVal == 1 && rightVal == 0) {
    // Case 3: Right sees Black (Line) -> Turn Left
    turnLeft();
  } 
  else if (leftVal == 0 && rightVal == 0) {
    // Case 4: Both see Black (Line) -> Stop
    stopMotors();
  }

  delay(10); // Small delay for stability
}

//================================================================
//                 MOTOR CONTROL FUNCTIONS
//================================================================

/**
 * @brief Moves both motors forward.
 */
void moveForward() {
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);

  analogWrite(enable1Pin, leftSpeed);
  analogWrite(enable2Pin, rightSpeed);
}

/**
 * @brief Turns the robot left.
 * (Stops left motor, runs right motor)
 */
void turnLeft() {
  // Logic: Pivot Left
  digitalWrite(motor1Pin1, LOW); // Stop Left
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, HIGH); // Run Right
  digitalWrite(motor2Pin2, LOW);

  analogWrite(enable1Pin, leftSpeed);
  analogWrite(enable2Pin, rightSpeed);
}

/**
 * @brief Turns the robot right.
 * (Runs left motor, stops right motor)
 */
void turnRight() {
  // Logic: Pivot Right
  digitalWrite(motor1Pin1, HIGH); // Run Left
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);  // Stop Right
  digitalWrite(motor2Pin2, LOW);

  analogWrite(enable1Pin, leftSpeed);
  analogWrite(enable2Pin, rightSpeed);
}

/**
 * @brief Stops both motors.
 */
void stopMotors() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);

  analogWrite(enable1Pin, 0);
  analogWrite(enable2Pin, 0);
}