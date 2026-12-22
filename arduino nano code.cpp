// smart_traffic_nano.ino
// Smart Traffic Monitoring and Real-Time Congestion Alert System (Arduino Nano)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pins (matches report Section 6.1)
const uint8_t IR_PINS[4] = {2, 3, 4, 5};
const uint8_t TRIG_PIN = 6;
const uint8_t ECHO_PIN = 7;
const uint8_t LED_PIN = 8;
const uint8_t BUZZER_PIN = 9;

// LCD I2C address (commonly 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor & classification config
const bool IR_ACTIVE_LOW = true;
const unsigned long DEBOUNCE_MS = 120;
const unsigned long WINDOW_MS = 10000;      // 10s density window
const float D_MIN_CM = 15.0f;               // Obstruction threshold
const unsigned long T_OBS_MS = 3000;        // Hold time for obstruction
const unsigned long EVENT_TTL_MS = 15000;   // Simulated phone event lifetime

// IR edge tracking
int lastRaw[4];
int stableState[4];
unsigned long lastDebounce[4];
unsigned int windowCounts[4] = {0, 0, 0, 0};
unsigned int lastWindowCounts[4] = {0, 0, 0, 0};

// Obstruction tracking
unsigned long obsStartMs = 0;
bool obsActive = false;

// Simulated phone event state: 0=NONE, 1=PHONE01, 2=PHONE02, 3=PHONE03
uint8_t activeEvent = 0;
unsigned long eventExpiresMs = 0;

// Window timer & non-blocking alert timer
unsigned long windowStartMs = 0;
unsigned long alertTickMs = 0;
bool alertToggle = false;

enum SystemState {
  STATE_NORMAL = 0,
  STATE_EVENT = 1,
  STATE_CONGESTION = 2,
  STATE_OBSTRUCTION = 3,
  STATE_EMERGENCY = 4
};

bool isDetected(int raw) {
  return IR_ACTIVE_LOW ? (raw == LOW) : (raw == HIGH);
}

const char* densityLabel(unsigned int c) {
  if (c <= 2) return "LOW";
  if (c <= 5) return "MED";
  return "HIGH";
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999.0f;
  return (duration * 0.0343f) / 2.0f;
}

void handleSerialCommands() {
  static String line = "";
  while (Serial.available() > 0) {
    char ch = (char)Serial.read();
    if (ch == '\n' || ch == '\r') {
      line.trim();
      if (line.length() > 0) {
        unsigned long now = millis();
        if (line.equalsIgnoreCase("EVENT:PHONE01")) {
          activeEvent = 1;
          eventExpiresMs = now + EVENT_TTL_MS;
        } else if (line.equalsIgnoreCase("EVENT:PHONE02")) {
          activeEvent = 2;
          eventExpiresMs = now + EVENT_TTL_MS;
        } else if (line.equalsIgnoreCase("EVENT:PHONE03")) {
          activeEvent = 3;
          eventExpiresMs = now + EVENT_TTL_MS;
        } else if (line.equalsIgnoreCase("EVENT:CLEAR")) {
          activeEvent = 0;
          eventExpiresMs = 0;
        }
      }
      line = "";
    } else {
      line += ch;
    }
  }
}

void updateAlerts(SystemState state) {
  unsigned long now = millis();
  switch (state) {
    case STATE_NORMAL:
      digitalWrite(LED_PIN, LOW);
      noTone(BUZZER_PIN);
      break;

    case STATE_EVENT:
      if (now - alertTickMs >= 500) {
        alertTickMs = now;
        alertToggle = !alertToggle;
        digitalWrite(LED_PIN, alertToggle ? HIGH : LOW);
      }
      noTone(BUZZER_PIN);
      break;

    case STATE_CONGESTION:
      if (now - alertTickMs >= 300) {
        alertTickMs = now;
        alertToggle = !alertToggle;
        digitalWrite(LED_PIN, alertToggle ? HIGH : LOW);
        if (alertToggle) tone(BUZZER_PIN, 1800, 120);
      }
      break;

    case STATE_OBSTRUCTION:
      digitalWrite(LED_PIN, HIGH);
      if (now - alertTickMs >= 800) {
        alertTickMs = now;
        alertToggle = !alertToggle;
        if (alertToggle) tone(BUZZER_PIN, 1200, 250);
      }
      break;

    case STATE_EMERGENCY:
      if (now - alertTickMs >= 120) {
        alertTickMs = now;
        alertToggle = !alertToggle;
        digitalWrite(LED_PIN, alertToggle ? HIGH : LOW);
      }
      tone(BUZZER_PIN, 2500);
      break;
  }
}

void updateLcd(SystemState state, int highRoad, float distCm) {
  lcd.setCursor(0, 0);
  char line0[17];
  snprintf(line0, sizeof(line0), "R1:%c R2:%c R3:%c R4:%c",
           densityLabel(lastWindowCounts[0])[0],
           densityLabel(lastWindowCounts[1])[0],
           densityLabel(lastWindowCounts[2])[0],
           densityLabel(lastWindowCounts[3])[0]);
  lcd.print(line0);
  for (int i = strlen(line0); i < 16; i++) lcd.print(' ');

  lcd.setCursor(0, 1);
  char line1[17] = "NORMAL          ";
  if (state == STATE_EMERGENCY) {
    snprintf(line1, sizeof(line1), "ALERT:EMERGENCY ");
  } else if (state == STATE_OBSTRUCTION) {
    snprintf(line1, sizeof(line1), "OBSTRUCT %.0fcm  ", distCm);
  } else if (state == STATE_CONGESTION) {
    snprintf(line1, sizeof(line1), "HIGH ROAD %d     ", highRoad + 1);
  } else if (state == STATE_EVENT) {
    snprintf(line1, sizeof(line1), "EVT: PHONE0%d    ", activeEvent);
  }
  lcd.print(line1);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  unsigned long now = millis();
  for (int i = 0; i < 4; i++) {
    pinMode(IR_PINS[i], INPUT);
    int r = digitalRead(IR_PINS[i]);
    lastRaw[i] = r;
    stableState[i] = r;
    lastDebounce[i] = now;
  }

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Traffic   ");
  lcd.setCursor(0, 1);
  lcd.print("Initializing... ");

  windowStartMs = now;
}

void loop() {
  unsigned long now = millis();
  handleSerialCommands();

  // Expire simulated phone events
  if (activeEvent != 0 && now > eventExpiresMs) {
    activeEvent = 0;
  }

  // Poll 4 IR sensors & count rising edges
  for (int i = 0; i < 4; i++) {
    int raw = digitalRead(IR_PINS[i]);
    if (raw != lastRaw[i]) {
      lastDebounce[i] = now;
      lastRaw[i] = raw;
    }
    if ((now - lastDebounce[i]) >= DEBOUNCE_MS && raw != stableState[i]) {
      bool prevDet = isDetected(stableState[i]);
      bool currDet = isDetected(raw);
      stableState[i] = raw;
      if (!prevDet && currDet) {
        windowCounts[i]++;
      }
    }
  }

  // Read HC-SR04 every ~500ms
  static float distCm = 999.0f;
  static unsigned long lastDistMs = 0;
  if (now - lastDistMs >= 500) {
    lastDistMs = now;
    distCm = readDistanceCm();
    if (distCm < D_MIN_CM) {
      if (obsStartMs == 0) obsStartMs = now;
      if ((now - obsStartMs) >= T_OBS_MS) obsActive = true;
    } else {
      obsStartMs = 0;
      obsActive = false;
    }
  }

  // Close density window & emit telemetry
  if (now - windowStartMs >= WINDOW_MS) {
    windowStartMs = now;
    int highRoad = -1;
    for (int i = 0; i < 4; i++) {
      lastWindowCounts[i] = windowCounts[i];
      windowCounts[i] = 0;
      if (lastWindowCounts[i] >= 6 && highRoad == -1) {
        highRoad = i;
      }
    }

    // Priority: EMERGENCY > OBSTRUCTION > CONGESTION > EVENT > NORMAL
    SystemState state = STATE_NORMAL;
    if (activeEvent == 3) {
      state = STATE_EMERGENCY;
    } else if (obsActive || activeEvent == 2) {
      state = STATE_OBSTRUCTION;
    } else if (highRoad != -1) {
      state = STATE_CONGESTION;
    } else if (activeEvent == 1) {
      state = STATE_EVENT;
    }

    updateLcd(state, highRoad, distCm);

    // Telemetry line for laptop/Termux dashboard
    Serial.print(F("DATA,"));
    for (int i = 0; i < 4; i++) {
      Serial.print(lastWindowCounts[i]);
      Serial.print(',');
    }
    Serial.print(distCm, 1);
    Serial.print(',');
    Serial.print(obsActive ? 1 : 0);
    Serial.print(',');
    Serial.print(activeEvent);
    Serial.print(',');
    Serial.println((int)state);
  }

  // Re-evaluate alert output continuously
  int highRoadNow = -1;
  for (int i = 0; i < 4; i++) {
    if (lastWindowCounts[i] >= 6) { highRoadNow = i; break; }
  }
  SystemState currentState = STATE_NORMAL;
  if (activeEvent == 3) currentState = STATE_EMERGENCY;
  else if (obsActive || activeEvent == 2) currentState = STATE_OBSTRUCTION;
  else if (highRoadNow != -1) currentState = STATE_CONGESTION;
  else if (activeEvent == 1) currentState = STATE_EVENT;

  updateAlerts(currentState);
}