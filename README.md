# Line Follower Car

A two-motor car that follows a line using two IR sensors and an L298N motor driver.

| Sketch | Board |
|---|---|
| `uno_line_follower` | Arduino Uno |
| `uno_adjustable_speed` | Arduino Uno, with separate forward and turning speeds |
| `esp32_line_follower` | ESP32 |

The sketches use different pins, and they do not all read the sensors the same way. Check the pins and the sensor logic in the sketch you use. If the car steers away from the line, swap the left and right turns.

`lesson-snippets` holds short pieces of code to explain the logic in class. They are not complete sketches and will not compile on their own.

## License

MIT. See [LICENSE](LICENSE).
