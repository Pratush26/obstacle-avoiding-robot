#include <Servo.h>
#include <NewPing.h>

// ================= PIN CONFIGURATION =================

#define SERVO_PIN 3

#define ULTRASONIC_SENSOR_TRIG 12
#define ULTRASONIC_SENSOR_ECHO 13

// Motor speeds
#define MAX_REGULAR_MOTOR_SPEED 140
#define MAX_MOTOR_ADJUST_SPEED 140

// Obstacle detection
#define DISTANCE_TO_CHECK 25
#define MAX_DISTANCE 400

// Movement durations
#define REVERSE_TIME 350
#define TURN_TIME 400

// Right motor
#define ENABLE_RIGHT_MOTOR 5
#define RIGHT_MOTOR_PIN_1 8
#define RIGHT_MOTOR_PIN_2 9

// Left motor
#define ENABLE_LEFT_MOTOR 6
#define LEFT_MOTOR_PIN_1 10
#define LEFT_MOTOR_PIN_2 11


// ================= OBJECTS =================

NewPing mySensor(
  ULTRASONIC_SENSOR_TRIG,
  ULTRASONIC_SENSOR_ECHO,
  MAX_DISTANCE
);

Servo myServo;

int leftDistance = 0;
int rightDistance = 0;


// ================= SETUP =================

void setup()
{
  Serial.begin(9600);

  pinMode(ENABLE_RIGHT_MOTOR, OUTPUT);
  pinMode(RIGHT_MOTOR_PIN_1, OUTPUT);
  pinMode(RIGHT_MOTOR_PIN_2, OUTPUT);

  pinMode(ENABLE_LEFT_MOTOR, OUTPUT);
  pinMode(LEFT_MOTOR_PIN_1, OUTPUT);
  pinMode(LEFT_MOTOR_PIN_2, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90);

  rotateMotor(0, 0);

  delay(1000);
}

// ================= DISTANCE SENSOR =================

int readDistance()
{
  unsigned int duration = mySensor.ping_median(5);

  int distance = mySensor.convert_cm(duration);

  // No echo means no obstacle detected within range
  if (distance == 0)
  {
    return MAX_DISTANCE;
  }
  return distance;
}

// ================= SERVO SCANNING =================

void scanDirections()
{
  // Look RIGHT first
  myServo.write(30);
  delay(300);

  rightDistance = readDistance();

  // Look LEFT
  myServo.write(150);
  delay(300);

  leftDistance = readDistance();

  // Return to CENTER
  myServo.write(90);
  delay(200);
}


// ================= MOVEMENT FUNCTIONS =================

void moveForward()
{
  rotateMotor(
    MAX_REGULAR_MOTOR_SPEED,
    MAX_REGULAR_MOTOR_SPEED
  );
}

void moveBackward()
{
  rotateMotor(
    -MAX_MOTOR_ADJUST_SPEED,
    -MAX_MOTOR_ADJUST_SPEED
  );
}

void turnRight()
{
  rotateMotor(
    -MAX_MOTOR_ADJUST_SPEED,
    MAX_MOTOR_ADJUST_SPEED
  );

  delay(TURN_TIME);
  rotateMotor(0, 0);
}


void turnLeft()
{
  rotateMotor(
    MAX_MOTOR_ADJUST_SPEED,
    -MAX_MOTOR_ADJUST_SPEED
  );

  delay(TURN_TIME);
  rotateMotor(0, 0);
}


// ================= OBSTACLE HANDLING =================

void handleObstacle()
{
  // STOP
  rotateMotor(0, 0);
  delay(100);

  // REVERSE
  moveBackward();
  delay(REVERSE_TIME);

  rotateMotor(0, 0);
  delay(100);

  scanDirections();

  // DECIDE TURNING DIRECTION
  if (rightDistance > leftDistance)
  {
    turnRight();
  }
  else
  {
    turnLeft();
  }

  rotateMotor(0, 0);
  delay(100);
}


// ================= MAIN LOOP =================

void loop()
{
  int frontDistance = readDistance();

  if (frontDistance > DISTANCE_TO_CHECK)
  {
    moveForward();
  }
  else
  {
    handleObstacle();
  }

  delay(50);
}


// ================= MOTOR CONTROL =================

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  // RIGHT MOTOR DIRECTION
  if (rightMotorSpeed < 0)
  {
    digitalWrite(RIGHT_MOTOR_PIN_1, LOW);
    digitalWrite(RIGHT_MOTOR_PIN_2, HIGH);
  }
  else
  {
    digitalWrite(RIGHT_MOTOR_PIN_1, HIGH);
    digitalWrite(RIGHT_MOTOR_PIN_2, LOW);
  }


  // LEFT MOTOR DIRECTION
  if (leftMotorSpeed < 0)
  {
    digitalWrite(LEFT_MOTOR_PIN_1, LOW);
    digitalWrite(LEFT_MOTOR_PIN_2, HIGH);
  }
  else
  {
    digitalWrite(LEFT_MOTOR_PIN_1, HIGH);
    digitalWrite(LEFT_MOTOR_PIN_2, LOW);
  }

  // MOTOR SPEED
  analogWrite(ENABLE_RIGHT_MOTOR, abs(rightMotorSpeed));
  analogWrite(ENABLE_LEFT_MOTOR, abs(leftMotorSpeed));
}