// ultrasonic_sensor_test.ino
// Tests HC-SR04 on TRIG=D6, ECHO=D7

const uint8_t TRIG_PIN = 6;
const uint8_t ECHO_PIN = 7;
const unsigned long ECHO_TIMEOUT_US = 30000; // ~5m max range

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) {
    return -1.0f; // Out of range / no echo
  }
  return (duration * 0.0343f) / 2.0f;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println(F("=== HC-SR04 Ultrasonic Test Started (TRIG=D6, ECHO=D7) ==="));
}

void loop() {
  float d = readDistanceCm();
  if (d < 0) {
    Serial.println(F("Distance: OUT_OF_RANGE / NO_ECHO"));
  } else {
    Serial.print(F("Distance: "));
    Serial.print(d, 1);
    Serial.println(F(" cm"));
  }
  delay(400);
}