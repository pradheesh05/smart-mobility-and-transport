// ir_sensor_test.ino
// Tests 4 IR obstacle sensors on D2, D3, D4, D5

const uint8_t IR_PINS[4] = {2, 3, 4, 5};
const bool IR_ACTIVE_LOW = true;          // Most IR modules output LOW on detection
const unsigned long DEBOUNCE_MS = 120;

int lastRawState[4];
int stableState[4];
unsigned long lastChangeTime[4];
unsigned long pulseCount[4] = {0, 0, 0, 0};

bool isDetected(int raw) {
  return IR_ACTIVE_LOW ? (raw == LOW) : (raw == HIGH);
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    pinMode(IR_PINS[i], INPUT);
    int r = digitalRead(IR_PINS[i]);
    lastRawState[i] = r;
    stableState[i] = r;
    lastChangeTime[i] = millis();
  }
  Serial.println(F("=== IR Sensor Test Started (D2..D5) ==="));
  Serial.println(F("Pass an object in front of each sensor to verify pulses."));
}

void loop() {
  unsigned long now = millis();
  bool changed = false;

  for (int i = 0; i < 4; i++) {
    int raw = digitalRead(IR_PINS[i]);
    if (raw != lastRawState[i]) {
      lastChangeTime[i] = now;
      lastRawState[i] = raw;
    }

    if ((now - lastChangeTime[i]) >= DEBOUNCE_MS && raw != stableState[i]) {
      bool prevDet = isDetected(stableState[i]);
      bool currDet = isDetected(raw);
      stableState[i] = raw;
      changed = true;

      // Count rising edge into detection (1 vehicle pulse)
      if (!prevDet && currDet) {
        pulseCount[i]++;
      }
    }
  }

  static unsigned long lastPrint = 0;
  if (changed || (now - lastPrint >= 1000)) {
    lastPrint = now;
    Serial.print(F("Road1(D2): ")); Serial.print(isDetected(stableState[0]) ? "DET " : "CLR "); Serial.print(pulseCount[0]);
    Serial.print(F(" | Road2(D3): ")); Serial.print(isDetected(stableState[1]) ? "DET " : "CLR "); Serial.print(pulseCount[1]);
    Serial.print(F(" | Road3(D4): ")); Serial.print(isDetected(stableState[2]) ? "DET " : "CLR "); Serial.print(pulseCount[2]);
    Serial.print(F(" | Road4(D5): ")); Serial.print(isDetected(stableState[3]) ? "DET " : "CLR "); Serial.println(pulseCount[3]);
  }
}