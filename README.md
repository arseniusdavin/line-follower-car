# Line Follower Car

A car that drives itself. Two IR sensors look for a line on the floor and the car steers to stay on it, with no phone or remote control. I use it to teach how a robot senses, decides and moves.

It has two motors and an L298N motor driver. For a car that you drive from a phone, see my esp32-cardboard-car project.

| Sketch | Board |
|---|---|
| `uno_line_follower` | Arduino Uno |
| `uno_adjustable_speed` | Arduino Uno, with separate forward and turning speeds |
| `esp32_line_follower` | ESP32 |

The sketches use different pins, and they do not all read the sensors the same way. Check the pins and the sensor logic in the sketch you use. If the car steers away from the line, swap the left and right turns.

`lesson-snippets` holds short pieces of code to explain the logic in class. They are not complete sketches and will not compile on their own.

## Status

I cleaned up the code for this repo. The complete sketches compile, but they have not been tested on the real hardware since then.

## License

MIT. See [LICENSE](LICENSE).
