#include <Servo.h>
#include <NewPing.h>

// ================= PIN CONFIGURATION =================

#define SERVO_PIN 3

#define ULTRASONIC_SENSOR_TRIG 12
#define ULTRASONIC_SENSOR_ECHO 13

// Motor speeds
#define MAX_REGULAR_MOTOR_SPEED 125
#define MAX_MOTOR_ADJUST_SPEED 125

// Obstacle detection
#define DISTANCE_TO_CHECK 30
#define MAX_DISTANCE 400

// Movement durations
#define REVERSE_TIME 300
#define NORMAL_TURN_TIME 250
#define DEAD_END_TURN_TIME 400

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


// Remember the previous turning direction
bool lastTurnLeft = false;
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
  delay(500);
}


// ================= DISTANCE SENSOR =================

int readDistance()
{
  unsigned int duration = mySensor.ping_median(5);

  int distance = mySensor.convert_cm(duration);
  return distance;
}


// ================= SERVO SCANNING =================

void scanDirections()
{
  // Look left
  myServo.write(150);
  delay(400);

  leftDistance = readDistance();

  // Look right
  myServo.write(30);
  delay(400);

  rightDistance = readDistance();

  // Return to center
  myServo.write(90);
  delay(400);
}


// ================= TURNING FUNCTIONS =================

void turnLeft(int duration)
{
  rotateMotor(
    MAX_MOTOR_ADJUST_SPEED,
    -MAX_MOTOR_ADJUST_SPEED
  );

  lastTurnLeft = true;
  delay(duration);
  rotateMotor(0, 0);
}


void turnRight(int duration)
{
  rotateMotor(
    -MAX_MOTOR_ADJUST_SPEED,
    MAX_MOTOR_ADJUST_SPEED
  );

  lastTurnLeft = false;
  delay(duration);
  rotateMotor(0, 0);
}


// ================= OBSTACLE HANDLING =================

void handleObstacle()
{
  // Stop
  rotateMotor(0, 0);
  delay(200);

  // Reverse
  rotateMotor(
    -MAX_MOTOR_ADJUST_SPEED,
    -MAX_MOTOR_ADJUST_SPEED
  );

  delay(REVERSE_TIME);

  rotateMotor(0, 0);
  delay(300);


  // Calculate distanceLeft, distanceRight
  scanDirections();


  // Determine whether each side has a valid clear path.
  // A zero reading is treated as UNKNOWN, not automatically clear.
  bool leftClear = distanceLeft >= DISTANCE_TO_CHECK;

  bool rightClear = distanceRight >= DISTANCE_TO_CHECK;


  // Both sides are blocked or readings are uncertain
  if (!leftClear && !rightClear)
  {
    // Try alternating directions
    if (lastTurnLeft)
    {
      turnRight(DEAD_END_TURN_TIME);
    }
    else
    {
      turnLeft(DEAD_END_TURN_TIME);
    }
  }

  // Left is clear, right is blocked
  else if (leftClear && !rightClear)
  {
    turnLeft(NORMAL_TURN_TIME);
  }

  // Right is clear, left is blocked
  else if (rightClear && !leftClear)
  {
    turnRight(NORMAL_TURN_TIME);
  }

  // Both sides are clear
  else
  {
    if (distanceLeft > distanceRight)
    {
      turnLeft(NORMAL_TURN_TIME);
    }
    else if (distanceRight > distanceLeft)
    {
      turnRight(NORMAL_TURN_TIME);
    }
    else
    {
      // Similar clearance: alternate direction
      if (lastTurnLeft)
      {
        turnRight(NORMAL_TURN_TIME);
      }
      else
      {
        turnLeft(NORMAL_TURN_TIME);
      }
    }
  }

  delay(200);
}


// ================= MAIN LOOP =================

void loop()
{
  int distance = readDistance();

  // Only react when a valid reading detects an obstacle.
  if (distance > 0 && distance < DISTANCE_TO_CHECK)
  {
    handleObstacle();
  }
  else
  {
    // No nearby obstacle detected
    rotateMotor(
      MAX_REGULAR_MOTOR_SPEED,
      MAX_REGULAR_MOTOR_SPEED
    );
  }

  delay(50);
}


// ================= MOTOR CONTROL =================

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  // Right motor direction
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


  // Left motor direction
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


  // Motor speed
  analogWrite(ENABLE_RIGHT_MOTOR, abs(rightMotorSpeed));
  analogWrite(ENABLE_LEFT_MOTOR, abs(leftMotorSpeed));
}
