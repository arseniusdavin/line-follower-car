void loop() {
  int L = digitalRead(2);
  int R = digitalRead(3);

  if (L == HIGH && R == HIGH) moveForward();
  if (L == LOW) turnLeft();
  if (R == LOW) turnRight();
}

void moveForward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  analogWrite(enA, 150);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
  analogWrite(enB, 150);
}