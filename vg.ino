#define LEFT_TRIG 2
#define LEFT_ECHO 3

#define RIGHT_TRIG 4
#define RIGHT_ECHO 5

#define LEFT_BUZZER 8
#define RIGHT_BUZZER 9

#define DISTANCE_LIMIT 100

long leftDistance;
long rightDistance;

long getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0)
    return 999;

  long distance = duration * 0.0343 / 2;

  return distance;
}

void setup()
{
  pinMode(LEFT_TRIG, OUTPUT);
  pinMode(LEFT_ECHO, INPUT);

  pinMode(RIGHT_TRIG, OUTPUT);
  pinMode(RIGHT_ECHO, INPUT);

  pinMode(LEFT_BUZZER, OUTPUT);
  pinMode(RIGHT_BUZZER, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
  // Read left sensor
  leftDistance = getDistance(LEFT_TRIG, LEFT_ECHO);

  delay(60);

  // Read right sensor
  rightDistance = getDistance(RIGHT_TRIG, RIGHT_ECHO);

  Serial.print("Left: ");
  Serial.print(leftDistance);
  Serial.print(" cm | Right: ");
  Serial.print(rightDistance);
  Serial.println(" cm");

  // Left obstacle detection
  if (leftDistance <= DISTANCE_LIMIT)
  {
    digitalWrite(LEFT_BUZZER, HIGH);
  }
  else
  {
    digitalWrite(LEFT_BUZZER, LOW);
  }

  // Right obstacle detection
  if (rightDistance <= DISTANCE_LIMIT)
  {
    digitalWrite(RIGHT_BUZZER, HIGH);
  }
  else
  {
    digitalWrite(RIGHT_BUZZER, LOW);
  }

  delay(50);
}
