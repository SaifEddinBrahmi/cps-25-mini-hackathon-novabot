# Solution Description

## Overview
Briefly describe your approach to completing the four main phases:

Our team developed all modules in parallel, but debugging was done sequentially — each phase was tested only after confirming the previous one was fully functional.

Line Following: Hatem, Ines and Saif handled IR sensor calibration and PID tuning for stable tracking.

Balancing: Aymen implemented IMU-based balance control using a PID loop to maintain stability on the bridge.

Autonomous Navigation: Jridi developed the FSM and odometry logic for autonomous decision-making.

Integration & Testing: Once modules were stable, we integrated them under one FSM.


## System Architecture
- Describe your overall software architecture.
  Our system followed a modular FSM-based architecture with three main modules: Line Follower, Balancer, and Autonomous Navigator, all coordinated by a central controller.
  
- How are sensors, motors, and controllers organized?
  Sensors: IR sensors handled line detection; the IMU provided pitch data for balancing; wheel encoders supported odometry.

Motors: Two DC motors were controlled via PWM signals, adjusted through PID outputs depending on the active state.

Controllers: Each module had its own PID loop, and state transitions were managed by the FSM.

- Did you use Lingua Franca or the Pico SDK directly? Why?
  We used the Pico SDK directly for lower-level hardware control and faster debugging, as it gave us full access to the Pololu 3pi+ functions and as we have previously worked with in class.
  
- Include a small diagram if possible.
  ------------------------
  Finite State Machine
  (Line Follow / Balance / 
     Autonomous Modes)
  ----------------------
            |
            |
            |
  ----------------------
     Control Layer     
  (PID Loops per Mode)
  ---------------------
            |
            |
            |
  -----------------------
  Sensors   │  Motors  
  (IR,IMU,  │ (PWM PID 
   Encoders)│ Control)
  -----------------------
   

## Behavior and Control Strategies
(FSM)
Our robot uses a multi-state FSM combining line-following, intersection navigation, balancing, and autonomous modes. The states are:

CALIBRATION

Initial state at startup.

Sensors are calibrated for black/white detection using calibrate_sensors().

Motors are briefly activated during calibration.

LINE_FOLLOWING

Core navigation along the track using PID control (PID() and forwardPID()).

Continuously reads line sensors, calculates error, and adjusts motor speeds.

Display updates sensor values and PID outputs.

INTERSECTION_NAVIGATION (n=0 → n=6)

Each intersection is detected via sensor thresholds.

Actions include:

advance_until_middle_white() → move forward until middle sensor detects white.

turn_left_until_sensors_black() or turn_right_until_sensors_black() → turn at intersections.

Each intersection increments the n counter, controlling the FSM flow.

AUTOPILOT_MODE (triggered at n=6 + white detected)

Switches to precise autonomous movements using encoders and PID-based wheel synchronization.

Functions like move_straight() and turn_left_90() handle navigation with distance/angle accuracy.

BALANCE_ON_RAMP

Uses gyroscope data from the IMU.

Applies a PD controller (balance_on_ramp()) to stabilize the robot on ramps or bridges.

Corrects motor speeds continuously based on tilt angle and angular velocity.

CELEBRATION / STOP

After completing autonomous mode, executes celebration().

Spins motors, flashes RGB LEDs, and displays a message on the OLED.

Ends with full stop and infinite loop.

State transitions are triggered by:

Sensor readings (line detection, white/black thresholds).

Counters (intersection n value).

Timer or elapsed time (for balancing).

Completion flags of autonomous sequences.



## Reflections (Optional)
- If you had one more day, what would you improve or extend?

    We'd definitely improve the balance thing. We spent so much time trying to work lingua franca which cost s a lot of time in the first day i think if we had one more day maybe it would have allowed us to enhance the balancer and maybe move to really debugging the autonomous phase of the project. Or maybe we would have had time to understand deeply the syntax and every needed detail of the project because it would definitely help in the debugging and understanding the issues, relying on the copilots didn't help at every and each time
    

- How could your solution scale to more complex environments?
 It has modular FSM desing so adding a new machine state is easy to implement and the behavior of each phase is modular . Also thresholds and PID gains are defined as constants.

For complex environments, these can be made dynamic. Encoder-based autonomous routines can scale to longer paths or multi-intersection tracks.and a lot of other things but mainly these are the points worth mentioning.

