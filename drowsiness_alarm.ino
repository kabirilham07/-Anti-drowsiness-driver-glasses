const int IR_PIN = 2, Y_LED = 4, R_LED = 5, BUZZ = 6, VIB = 7;
const unsigned long BLINK_MAX = 450, STAGE1_MS = 1200, STAGE2_MS = 2000, WIN_MS = 120000;

bool closed = false, logged = false, hiTone = false;
unsigned long closeStart = 0, lastTone = 0, events[3] = {0, 0, 0};
int evIdx = 0;

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(Y_LED, OUTPUT); pinMode(R_LED, OUTPUT);
  pinMode(BUZZ, OUTPUT);  pinMode(VIB, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();
  if (digitalRead(IR_PIN) == HIGH) {
    if (!closed) { closed = true; closeStart = now; logged = false; }
    unsigned long dur = now - closeStart;

    if (dur >= STAGE2_MS) {
      digitalWrite(Y_LED, LOW); digitalWrite(R_LED, HIGH); digitalWrite(VIB, HIGH);
      if (now - lastTone >= 150) {
        lastTone = now; hiTone = !hiTone;
        tone(BUZZ, hiTone ? 2400 : 1600);
      }
      if (!logged) { logged = true; logEvent(now); }
    } else if (dur >= STAGE1_MS) {
      digitalWrite(Y_LED, HIGH); digitalWrite(R_LED, LOW); digitalWrite(VIB, HIGH);
      tone(BUZZ, 1200, 100);
    }
  } else if (closed) {
    closed = false; logged = false;
    digitalWrite(Y_LED, LOW); digitalWrite(R_LED, LOW); digitalWrite(VIB, LOW);
    noTone(BUZZ);
  }
}

void logEvent(unsigned long now) {
  events[evIdx] = now; evIdx = (evIdx + 1) % 3;
  int count = 0;
  for (int i = 0; i < 3; i++) if (events[i] > 0 && now - events[i] <= WIN_MS) count++;
  Serial.println(count >= 3 ? "[WARNING] Repeated fatigue! Pull over." : "[CRITICAL] Microsleep detected!");
}
