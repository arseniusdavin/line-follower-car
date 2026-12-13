void loop() {
  int left = digitalRead(2);
  int right = digitalRead(3);

  if (left == HIGH && right == HIGH) { 
    // Both on white - Go Forward
  } else if (left == LOW) { 
    // Left sensor hit black - Turn Left
  } else if (right == LOW) {
    // Right sensor hit black - Turn Right
  }
}