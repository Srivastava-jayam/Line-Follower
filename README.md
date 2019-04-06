# Line Follower

Arduino Nano robot that follows a black tape line on white paper using 8 IR sensors, two N20 motors and PID.

![wiring](docs/wiring.svg)

Parts list: [docs/parts.md](docs/parts.md)

## How to use

1. Upload `motor_test` and check that both motors turn the right way.
2. Upload `sensor_test` and check in the serial monitor (9600) that the values go up over black.
3. Set `BATTERY` in `line_follower.ino` to the measured pack voltage and upload it.
4. Put the robot on a straight part of the line and switch it on. It calibrates for a few seconds and then starts.

Keep the battery off while USB is plugged in.

## PID

Start slow with only `KP`, add `KD` if it overshoots, then increase `BASE_SPEED`.

Made by Jayam Srivastava
