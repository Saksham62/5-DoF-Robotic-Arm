# 5-DoF Robotic Arm

An Arduino Mega-based robotic arm designed to perform controlled pick-and-place operations using DC motors and a motorized gripper. The project focuses on multi-axis motor control, timed joint positioning, object manipulation, and basic robotic automation.

## Overview

The **5-DoF Robotic Arm** is an embedded robotics project developed to explore robotic manipulation and coordinated motor control.

The arm uses five DC motors to control its movement and gripping mechanism. An Arduino Mega acts as the main controller, coordinating motor movements through motor driver circuits.

The system follows a programmed sequence to move the arm towards a predefined picking position, grip an object, lift it, rotate towards a placement position, and release the object.

A 16×2 LCD provides real-time feedback about motor movements and the current operation.

## Key Features

- **5-Motor Control:** Independent control of five DC motors.
- **Multi-Axis Movement:** Controls the base, arm joints, and wrist.
- **Pick-and-Place Operation:** Executes a predefined object-picking and placement sequence.
- **Motorized Gripper:** Opens and closes to hold and release objects.
- **Timed Positioning:** Estimates joint movement using calibrated motor rotation times.
- **Movement Control:** Controls motor direction, speed, and movement duration.
- **LCD Feedback:** Displays motor status, estimated movement speed, and operation progress.
- **Motor Testing:** Includes a separate program for testing individual and multiple motors simultaneously.

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Mega 2560 | Main controller |
| DC Motors (5) | Robotic arm movement and gripper operation |
| Motor Driver Circuits | Motor direction and speed control |
| 16×2 LCD | Displays movement and operation status |
| Robotic Arm Frame | Mechanical structure |
| External Power Supply | Supplies power to the motors |

## Software & Technologies

- **Programming Language:** C/C++
- **Development Environment:** Arduino IDE
- **Microcontroller:** Arduino Mega 2560
- **Motor Control:** PWM and digital GPIO control
- **Display Interface:** Parallel LCD communication
- **Control Method:** Open-loop, time-based motor positioning

## System Architecture

The robotic arm consists of three major subsystems:

### 1. Control Unit
The Arduino Mega processes the programmed movement sequence and generates control signals for the motors.

### 2. Motor Control Unit
Motor driver circuits control the direction and activation of individual DC motors. PWM signals are used to regulate motor drive levels.

### 3. Display Unit
The 16×2 LCD displays the current motor operation, estimated angular speed, and task completion status.

## Working Principle

The main program executes a predefined pick-and-place sequence.

### Step 1: Initialization
- Initializes the LCD and motor control pins.
- Sets initial joint angle estimates.
- Defines target angles for the picking position.
- Displays the system initialization status.

### Step 2: Move to Picking Position
The Arduino commands the four arm movement motors to reach their predefined target positions.

### Step 3: Object Gripping
The fifth motor operates the gripper to hold the object.

### Step 4: Object Lifting
The elbow motor moves the arm upwards to lift the object.

### Step 5: Base Rotation
The base motor rotates the arm towards the designated placement position.

### Step 6: Object Placement
The elbow motor lowers the arm, and the gripper releases the object.

### Step 7: Task Completion
The LCD displays a completion message after the programmed sequence finishes.

## Motor Control and Position Estimation

The main program uses time-based motor control to estimate joint positions.

The movement duration is calculated using:

\[
T = \frac{\Delta\theta}{360}\times T_{360}
\]

Where:

- \(T\) = Required motor movement time
- \(\Delta\theta\) = Required angular displacement
- \(T_{360}\) = Time taken by the motor to complete one full rotation

The program uses calibrated motor rotation times and predefined PWM values to control movement.

It also maintains an internal estimate of the current motor angles and applies angular constraints to prevent programmed positions from exceeding configured limits.

**Note:** The current implementation estimates position using movement duration. It does not use encoder feedback for actual joint-angle measurement.

## Repository Structure

```text
5-DoF-Robotic-Arm/
│
├── Robotic_Arm.ino
│   └── Main robotic arm control and pick-and-place sequence
│
├── run_all_motors.ino
│   └── Individual and simultaneous motor testing
│
└── README.md
```

## Getting Started

### Prerequisites

- Arduino IDE
- Arduino Mega 2560
- Required motor driver circuits
- Five DC motors
- 16×2 LCD

### Clone the Repository

```bash
git clone https://github.com/Saksham62/5-DoF-Robotic-Arm.git
```

Navigate to the project directory:

```bash
cd 5-DoF-Robotic-Arm
```

### Uploading the Main Program

1. Connect the Arduino Mega to your computer.
2. Open `Robotic_Arm.ino` in Arduino IDE.
3. Select Arduino Mega 2560 from the Boards menu.
4. Verify the motor driver and LCD connections.
5. Upload the program.
6. Power the motors using a suitable external power supply.

### Testing the Motors

Before running the complete pick-and-place sequence:

1. Open `run_all_motors.ino`.
2. Upload it to the Arduino Mega.
3. Observe individual motor operation.
4. Test paired and three-motor simultaneous operation.
5. Verify motor directions and driver connections.

**Important:** Do not power the DC motors directly from the Arduino. Use suitable motor drivers and an appropriately rated external power supply with a common ground.

## Project Demonstration

Watch the complete working demonstration of the robotic arm:

[**▶ Watch Project Demonstration**]([PASTE_YOUR_GOOGLE_DRIVE_LINK_HERE](https://drive.google.com/file/d/1VGa0h7XPRWXq-my4BsL4bct2bstBYTjT/view?usp=drive_link))

## Future Improvements

- Encoder-based closed-loop motor positioning.
- Inverse kinematics for accurate joint positioning.
- Workspace and reachable-point analysis.
- Object detection and automated picking.
- Color-based object sorting.
- Wireless control and remote operation.
- Improved trajectory planning and coordinated motion.
- Integration with computer vision systems.

## Learning Outcomes

This project provided practical experience in:

- Arduino Mega programming.
- DC motor interfacing and control.
- PWM-based motor speed control.
- Multi-motor coordination.
- Robotic arm movement and positioning.
- Basic pick-and-place automation.
- Embedded system development.
- Hardware debugging and calibration.

## Author

**Saksham**

Electronics and Communication Engineering Student

GitHub: [@Saksham62](https://github.com/Saksham62)

---

*An exploration of embedded systems, robotics, motor control, and industrial automation.*
