#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 9, 13);

// Defining motor control pins
const int dirPins[4][2] = {
  { 22, 23 }, { 28, 29 }, { 46, 47 }, { 38, 39 }
};
const int pwmPins[4] = { 2, 3, 6, 7 };
const float motorTimes[4] = { 15.0, 48.0, 32.0, 4.0 };  // Time (in sec) taken by motor to rotate 360 deg.
const int motorPWM = 100;

// Pinouts for Gripper control
const int gripperDir1 = 52;
const int gripperDir2 = 53;
const int gripperPWM = 8;

// Current angles (initial position)
float currentAngles[4] = { 180.0, 60.0, 45.0, 180.0 };

// Target angles to reach the object (pick position)
float targetAngles[4] = { 0.0, 30.0, 5.0, 90.0 };

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  printLCD("Initializing...", "");
  delay(1000);

  // Declaring motor pins as outputs
  for (int i = 0; i < 4; i++) {
    pinMode(dirPins[i][0], OUTPUT);
    pinMode(dirPins[i][1], OUTPUT);
    pinMode(pwmPins[i], OUTPUT);
  }

  // Declaring gripper pins as outputs
  pinMode(gripperDir1, OUTPUT);
  pinMode(gripperDir2, OUTPUT);
  pinMode(gripperPWM, OUTPUT);

  printLCD("Robot Starting...", "");
  delay(1500);

  // Clamp target angles to avoid limits
  targetAngles[0] = constrain(targetAngles[0], 1.0, 359.0);
  targetAngles[1] = constrain(targetAngles[1], -60.0, 90.0);
  targetAngles[2] = constrain(targetAngles[2], -60.0, 90.0);
  targetAngles[3] = constrain(targetAngles[3], 0.0, 360.0);

  // Step 1: Move to pick position
  for (int i = 0; i < 4; i++) {
    moveMotorToAngle(i, targetAngles[i]);
  }
  printLCD("All motors moved.", "");
  delay(1000);

  // Step 2: Grab the object
  gripperClose();

  // Step 3: Lift using elbow
  moveMotorToAngle(2, 50.0);  // elbow up

  // Step 4: Rotate base to place position
  moveMotorToAngle(0, 90.0);  // base rotate

  // Step 5: Lower elbow
  moveMotorToAngle(2, 5.0);  // elbow down

  // Step 6: Release object
  gripperOpen();

  printLCD("Task Complete", "");
}

void loop() {
  // Nothing here
}

void moveMotorToAngle(int motorIndex, float targetAngle) {
  float diff = targetAngle - currentAngles[motorIndex];

  // Wrap-around for circular axes for base and wrist
  if (motorIndex == 0 || motorIndex == 3) {
    if (diff > 180.0) diff -= 360.0;
    if (diff < -180.0) diff += 360.0;
  }

  // Determining motor direction
  int direction = (diff > 0) ? 1 : -1;
  digitalWrite(dirPins[motorIndex][0], direction == 1 ? HIGH : LOW);
  digitalWrite(dirPins[motorIndex][1], direction == 1 ? LOW : HIGH);
  diff = abs(diff);  // Make angle difference positive for time calculation

  // Calculating move time in ms based on rotation speed
  float moveTime = diff * (motorTimes[motorIndex] / 360.0) * 1000.0;
  float speedDegPerSec = (moveTime > 0) ? (diff / (moveTime / 1000.0)) : 0.0;

  // Displaying speed of motors on LCD
  char line1[17], line2[17], speedStr[8];
  sprintf(line1, "Motor %d Moving", motorIndex + 1);
  dtostrf(speedDegPerSec, 5, 1, speedStr);
  sprintf(line2, "%s deg/sec", speedStr);
  printLCD(line1, line2);

  Serial.print("Motor ");
  Serial.print(motorIndex + 1);
  Serial.print(" moving ");
  Serial.print(diff);
  Serial.print(" degrees at ");
  Serial.print(speedDegPerSec);
  Serial.println(" deg/sec");

  analogWrite(pwmPins[motorIndex], motorPWM);  // Start motor
  delay((unsigned long)moveTime);              // Wait for motion duration

  delayAndBrake(motorIndex);                        // Stop motor after motion
  updateCurrentAngle(motorIndex, diff, direction);  // Update internal angle state
  delay(500);                                      
}

// Function to close the gripper
void gripperClose() {
  printLCD("Closing Gripper", "");
  Serial.println("Closing Gripper");

  digitalWrite(gripperDir1, HIGH);
  digitalWrite(gripperDir2, LOW);
  analogWrite(gripperPWM, 150);
  delay(1200);  

  // Stop gripper
  digitalWrite(gripperDir1, HIGH);
  digitalWrite(gripperDir2, HIGH);
  analogWrite(gripperPWM, 0);

  printLCD("Object Picked!", "");
  Serial.println("Gripper Closed");
  delay(1000);
}

// Function to open the gripper
void gripperOpen() {
  printLCD("Opening Gripper", "");
  Serial.println("Opening Gripper");

  digitalWrite(gripperDir1, LOW);
  digitalWrite(gripperDir2, HIGH);
  analogWrite(gripperPWM, 150);
  delay(1200); 

  // Stop gripper
  digitalWrite(gripperDir1, HIGH);
  digitalWrite(gripperDir2, HIGH);
  analogWrite(gripperPWM, 0);

  printLCD("Object Released", "");
  Serial.println("Gripper Opened");
  delay(1000);
}

// Function to stop the motor by braking
void delayAndBrake(int motorIndex) {
  digitalWrite(dirPins[motorIndex][0], HIGH);
  digitalWrite(dirPins[motorIndex][1], HIGH);
  analogWrite(pwmPins[motorIndex], 0);
}

// Function to update internal angle of the motor after movement
void updateCurrentAngle(int motorIndex, float diff, int direction) {
  currentAngles[motorIndex] += (diff * direction);

  if (motorIndex == 0 || motorIndex == 3) {
    if (currentAngles[motorIndex] >= 360.0) currentAngles[motorIndex] -= 360.0;
    if (currentAngles[motorIndex] < 0.0) currentAngles[motorIndex] += 360.0;
  } else {
    currentAngles[motorIndex] = constrain(currentAngles[motorIndex], -60.0, 90.0);
  }

  Serial.print("Motor ");
  Serial.print(motorIndex + 1);
  Serial.print(" now at ");
  Serial.print(currentAngles[motorIndex]);
  Serial.println(" degrees.");
}

// Helper function to print two lines on LCD
void printLCD(const char* line1, const char* line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}
