// Defining motor pins
const int m1_PIN1 = 28, m1_PIN2 = 29;
const int m2_PIN1 = 22, m2_PIN2 = 23;
const int m3_PIN1 = 46, m3_PIN2 = 47;
const int m4_PIN1 = 38, m4_PIN2 = 39;
const int m5_PIN1 = 52, m5_PIN2 = 53;

// Defining Enable pins
const int m1_EN = 2;
const int m2_EN = 3;
const int m3_EN = 6;
const int m4_EN = 7;
const int m5_EN = 8;

void setup() {
  // Set motor pins as output
  pinMode(m1_PIN1, OUTPUT);
  pinMode(m1_PIN2, OUTPUT);
  
  pinMode(m2_PIN1, OUTPUT);
  pinMode(m2_PIN2, OUTPUT);
  
  pinMode(m3_PIN1, OUTPUT);
  pinMode(m3_PIN2, OUTPUT);
  
  pinMode(m4_PIN1, OUTPUT);
  pinMode(m4_PIN2, OUTPUT);
  
  pinMode(m5_PIN1, OUTPUT);
  pinMode(m5_PIN2, OUTPUT);

  // Set enable pins as output
  pinMode(m1_EN, OUTPUT);
  pinMode(m2_EN, OUTPUT);
  pinMode(m3_EN, OUTPUT);
  pinMode(m4_EN, OUTPUT);
  pinMode(m5_EN, OUTPUT);
}

void loop() {
  // Run each motor individually (M1, M2, M3, M4, M5)
  runMotor(m1_PIN1, m1_PIN2, m1_EN);
  runMotor(m2_PIN1, m2_PIN2, m2_EN);
  runMotor(m3_PIN1, m3_PIN2, m3_EN);
  runMotor(m4_PIN1, m4_PIN2, m4_EN);
  runMotor(m5_PIN1, m5_PIN2, m5_EN);
  delay(1000);

  // Run pairs of motors (M1, M5), (M2, M4), (M3, M1)
  runMultipleMotors(m1_PIN1, m1_PIN2, m1_EN, m5_PIN1, m5_PIN2, m5_EN);
  runMultipleMotors(m2_PIN1, m2_PIN2, m2_EN, m4_PIN1, m4_PIN2, m4_EN);
  runMultipleMotors(m3_PIN1, m3_PIN2, m3_EN, m1_PIN1, m1_PIN2, m1_EN);
  delay(1000);

  // Run 3 motors at once (M1, M2, M5), (M3, M4, M1)
  runThreeMotors(m1_PIN1, m1_PIN2, m1_EN, m2_PIN1, m2_PIN2, m2_EN, m5_PIN1, m5_PIN2, m5_EN);
  runThreeMotors(m3_PIN1, m3_PIN2, m3_EN, m4_PIN1, m4_PIN2, m4_EN, m1_PIN1, m1_PIN2, m1_EN);
  delay(1000);
}

// Function to run 1 motor
void runMotor(int pin1, int pin2, int enPin) {
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  digitalWrite(enPin, HIGH);
  delay(500);

  digitalWrite(enPin, LOW);
  delay(500);
}

// Function to run 2 motors simultaneously
void runMultipleMotors(int pin1a, int pin2a, int enA, int pin1b, int pin2b, int enB) {
  digitalWrite(pin1a, HIGH);
  digitalWrite(pin2a, LOW);
  digitalWrite(enA, HIGH);
  digitalWrite(pin1b, HIGH);
  digitalWrite(pin2b, LOW);
  digitalWrite(enB, HIGH);
  delay(500);

  digitalWrite(enA, LOW);
  digitalWrite(enB, LOW);
  delay(500);
}

// Function to run 3 motors simultaneously
void runThreeMotors(int pin1a, int pin2a, int enA, int pin1b, int pin2b, int enB, int pin1c, int pin2c, int enC) {
  digitalWrite(pin1a, HIGH);
  digitalWrite(pin2a, LOW);
  digitalWrite(enA, HIGH);
  digitalWrite(pin1b, HIGH);
  digitalWrite(pin2b, LOW);
  digitalWrite(enB, HIGH);
  digitalWrite(pin1c, HIGH);
  digitalWrite(pin2c, LOW);
  digitalWrite(enC, HIGH);
  delay(500);

  digitalWrite(enA, LOW);
  digitalWrite(enB, LOW);
  digitalWrite(enC, LOW);
  delay(500);
}
