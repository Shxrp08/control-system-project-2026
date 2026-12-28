# control-system-project-2026
2D Seesaw Ball Balancing System (PID Control)

An embedded control systems and mechanics project that balances a rolling ball at a target setpoint along a **1-DOF pivoting beam (seesaw)** using a **PID controller**. Unlike an open 2D planar ball-plate system, motion is constrained to a single longitudinal axis with angular tilt actuation, making it a classic benchmark for nonlinear coupling, gravity torque, and sensor noise handling.

## Overview

- **Courses:** Control Systems & Mechanics
- **Control Strategy:** Closed-loop PID control (optional inner/outer-loop cascade if beam angle is regulated separately)
- **Actuation:** Rotational tilt of the seesaw beam (e.g., servo motor, stepper motor, or DC gear motor with encoder)
- **Sensing:** Real-time ball position along the beam (e.g., ultrasonic sensor, ToF/LiDAR distance sensor, or IR/capacitive strip)

## System Mechanics & Dynamics

- **Constraints:** Pure rolling (no slip) assumption along the beam track; tilt angle $\theta$ governs gravitational acceleration along the beam.
- **Key Challenges:**
  - Coupling between beam tilt, ball acceleration, and actuator backlash/inertia
  - Dead zones, friction, and surface imperfections on the track
  - Measurement noise and latency affecting the derivative ($D$) term
