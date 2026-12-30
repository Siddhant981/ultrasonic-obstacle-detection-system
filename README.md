# Three-Direction Ultrasonic Obstacle Alert

An Arduino Uno project that reads three HC-SR04 ultrasonic sensors (front, left, and right) and communicates proximity conditions through an RGB LED and buzzer.

This project was developed as part of robotics training under the Automation & Coding Department (TRSKNCOE Training 2026) and demonstrated in Tinkercad.

## System behavior

- Measures distance in three directions.
- Prints each sensor reading to the Serial Monitor at 9600 baud.
- Activates the buzzer when a valid reading is below 100 cm.
- Uses an RGB indication with this priority:
  - **Red:** front reading below 100 cm.
  - **Green:** right reading below 50 cm, when the front condition is not active.
  - **Blue:** left reading between 20 cm and 40 cm, when neither higher-priority condition is active.
  - **Off:** none of the above conditions is active.
- Uses a finite echo timeout and treats a missing echo as an invalid measurement, not as an obstacle at zero distance.

## Pin map

| Signal | Arduino pin |
|---|---:|
| Front TRIG / ECHO | D10 / D11 |
| Left TRIG / ECHO | D13 / D12 |
| Right TRIG / ECHO | D8 / D9 |
| RGB red / green / blue | D4 / D5 / D6 |
| Buzzer | D3 |

Check the circuit and component wiring before uploading the sketch.

## Run

1. Open `obstacle_detection.ino` in the Arduino IDE.
2. Select Arduino Uno and the correct port, or open the corresponding Tinkercad circuit.
3. Verify the pin map and wiring.
4. Upload or start the simulation.
5. Open the Serial Monitor at **9600 baud**.

## Validation and scope

- **Environment:** Tinkercad simulation.
- **Physical hardware validation:** not claimed by this repository.
- The alert thresholds are simple rules for demonstration; they are not a certified collision-avoidance system.

## Engineering notes

- Sensor readings are obtained before alert outputs are evaluated, avoiding use of stale readings from the prior loop.
- `pulseIn()` uses a 30 ms timeout so a missing echo does not block the loop indefinitely.
- A 60 ms gap is inserted between sensor pings to reduce ultrasonic cross-talk.
- LED output uses explicit priority so only one directional indication is selected at a time.

## Current limitations

- No sensor calibration or measurement filtering.
- No confidence handling beyond the no-echo timeout.
- The threshold rules do not account for robot speed, braking distance, or obstacle motion.
- Tinkercad behavior does not replace physical validation.

## Possible next steps

- Log repeated measurements and quantify variation.
- Add a filtering stage and configurable thresholds.
- Test physical sensor placement and cross-talk.
- Separate sensing, decision, and output logic into reusable modules.
