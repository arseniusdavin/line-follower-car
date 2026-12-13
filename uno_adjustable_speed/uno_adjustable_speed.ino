// --- Motor A (Left Motor) Pins ---
const int enA = 9;
const int in1 = 8;
const int in2 = 7;

// --- Motor B (Right Motor) Pins ---
const int in3 = 6;
const int in4 = 5;
const int enB = 10;

// --- IR Sensor Pins ---
const int leftIR = 3;
const int rightIR = 2;

// --- Customisable Speeds (0 to 255) ---
const int forwardSpeed = 220;
const int turnSpeed = 200;
const int backwardSpeed = 220;

void setup() {
  // Configure motor control pins as outputs
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);

  // Configure IR sensor pins as inputs
  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);

  // Initialise serial communication at 9600 baud
  Serial.begin(9600);
}

void loop() {
  // Read sensor values
  int leftValue = digitalRead(leftIR);
  int rightValue = digitalRead(rightIR);

  // Assuming HIGH means black line detected
  bool leftOnBlack = (leftValue == HIGH);
  bool rightOnBlack = (rightValue == HIGH);

  // Print sensor states to Serial Monitor
  Serial.print("Left IR: ");
  Serial.print(leftValue);
  Serial.print(" | Right IR: ");
  Serial.print(rightValue);
  Serial.print(" | Action: ");

  // Determine movement based on sensor readings
  if (leftOnBlack == 0 && rightOnBlack == 0) {
    Serial.println("Moving Forward");
    moveForward(forwardSpeed, forwardSpeed);
  } 
  else if (leftOnBlack == 1 && rightOnBlack == 0) {
    Serial.println("Turning Left");
    turnLeft(turnSpeed, turnSpeed);
  } 
  else if (leftOnBlack == 0 && rightOnBlack == 1) {
    Serial.println("Turning Right");
    turnRight(turnSpeed, turnSpeed);
  } 
  else {
    Serial.println("Stopping");
    stopMotors();
  }
  
  // Brief delay to prevent flooding the serial monitor
  delay(100);
}

// --- Movement Functions with Speed Control ---

void moveForward(int speedLeft, int speedRight) {
  analogWrite(enA, speedLeft);
  analogWrite(enB, speedRight);
  
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward(int speedLeft, int speedRight) {
  analogWrite(enA, speedLeft);
  analogWrite(enB, speedRight);
  
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnLeft(int speedLeft, int speedRight) {
  analogWrite(enA, speedLeft);
  analogWrite(enB, speedRight);
  
  // Spin left motor backward and right motor forward
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight(int speedLeft, int speedRight) {
  analogWrite(enA, speedLeft);
  analogWrite(enB, speedRight);
  
  // Spin left motor forward and right motor backward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMotors() {
  // Speed is set to 0 to stop
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}