void loop() {
  int val = digitalRead(2);
  if (val == LOW) { // LOW usually means "Object Detected"
    digitalWrite(in1, HIGH);
    analogWrite(enA, 150);
  } else {
    analogWrite(enA, 0);
  }
}