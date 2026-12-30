namespace {
constexpr byte TRIG_FRONT = 10;
constexpr byte ECHO_FRONT = 11;
constexpr byte TRIG_LEFT = 13;
constexpr byte ECHO_LEFT = 12;
constexpr byte TRIG_RIGHT = 8;
constexpr byte ECHO_RIGHT = 9;

constexpr byte RED_PIN = 4;
constexpr byte GREEN_PIN = 5;
constexpr byte BLUE_PIN = 6;
constexpr byte BUZZER_PIN = 3;

constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
constexpr float SOUND_SPEED_CM_PER_US = 0.0343f;

long readDistanceCm(byte trigPin, byte echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  const unsigned long duration =
      pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return -1;  // No echo: keep this distinct from a near obstacle.
  }

  return static_cast<long>(
      (duration * SOUND_SPEED_CM_PER_US) / 2.0f);
}

bool isWithinRange(long distanceCm, long limitCm) {
  return distanceCm >= 0 && distanceCm < limitCm;
}

void setRgb(bool red, bool green, bool blue) {
  digitalWrite(RED_PIN, red ? HIGH : LOW);
  digitalWrite(GREEN_PIN, green ? HIGH : LOW);
  digitalWrite(BLUE_PIN, blue ? HIGH : LOW);
}

void printDistance(const __FlashStringHelper* label, long distanceCm) {
  Serial.print(label);
  if (distanceCm < 0) {
    Serial.println(F("No echo"));
  } else {
    Serial.print(distanceCm);
    Serial.println(F(" cm"));
  }
}
}  // namespace

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_LEFT, OUTPUT);
  pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT);
  pinMode(ECHO_RIGHT, INPUT);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_FRONT, LOW);
  digitalWrite(TRIG_LEFT, LOW);
  digitalWrite(TRIG_RIGHT, LOW);
  setRgb(false, false, false);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  const long frontCm = readDistanceCm(TRIG_FRONT, ECHO_FRONT);
  delay(60);  // Space pings to reduce cross-talk between sensors.

  const long rightCm = readDistanceCm(TRIG_RIGHT, ECHO_RIGHT);
  delay(60);

  const long leftCm = readDistanceCm(TRIG_LEFT, ECHO_LEFT);

  printDistance(F("Front: "), frontCm);
  printDistance(F("Right: "), rightCm);
  printDistance(F("Left: "), leftCm);

  const bool obstacleDetected =
      isWithinRange(frontCm, 100) ||
      isWithinRange(rightCm, 100) ||
      isWithinRange(leftCm, 100);

  digitalWrite(BUZZER_PIN, obstacleDetected ? HIGH : LOW);

  // Priority: front alert, then right alert, then left alert.
  if (isWithinRange(frontCm, 100)) {
    setRgb(true, false, false);
  } else if (isWithinRange(rightCm, 50)) {
    setRgb(false, true, false);
  } else if (leftCm > 20 && leftCm < 40) {
    setRgb(false, false, true);
  } else {
    setRgb(false, false, false);
  }

  delay(50);
}
