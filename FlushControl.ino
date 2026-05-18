#define PIN_LED        1
#define PIN_IN_LONG    0
#define PIN_IN_SHORT   2
#define PIN_OUT_LONG   3
#define PIN_OUT_SHORT  4
#define LOCK_DELAY_MS  5000
#define POLL_TIME_MS   100
#define PULSE_WIDTH_MS 1000

enum Status { S_IDLE, S_LOCKED, S_RELEASE };

void setup() {
  // put your setup code here, to run once:
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_IN_LONG , INPUT_PULLUP);
  pinMode(PIN_IN_SHORT, INPUT_PULLUP);
  pinMode(PIN_OUT_LONG , OUTPUT);
  pinMode(PIN_OUT_SHORT, OUTPUT);
  digitalWrite(PIN_OUT_LONG , LOW);
  digitalWrite(PIN_OUT_SHORT, LOW);
}

void loop() {
  static enum Status state = S_IDLE;
  static int  delayCounter = 1;
  // put your main code here, to run repeatedly:
  if(state == S_IDLE) {
    if(digitalRead(PIN_IN_LONG) == HIGH) {
      digitalWrite(PIN_LED, HIGH);
      digitalWrite(PIN_OUT_LONG, HIGH);
      delay(PULSE_WIDTH_MS);
      digitalWrite(PIN_LED, LOW);
      digitalWrite(PIN_OUT_LONG, LOW);
      delayCounter = LOCK_DELAY_MS / POLL_TIME_MS;
      state = S_LOCKED;
    } else if(digitalRead(PIN_IN_SHORT) == HIGH) {
      digitalWrite(PIN_LED, HIGH);
      digitalWrite(PIN_OUT_LONG, HIGH);
      delay(PULSE_WIDTH_MS / 2);
      digitalWrite(PIN_LED, LOW);
      delay(PULSE_WIDTH_MS / 2);
      digitalWrite(PIN_OUT_LONG, LOW);
      delayCounter = LOCK_DELAY_MS / POLL_TIME_MS;
      state = S_LOCKED;
    }
  } else if(state == S_LOCKED) {
    if(delayCounter == 0) {
      state = (digitalRead(PIN_IN_LONG) == HIGH || digitalRead(PIN_IN_SHORT) == HIGH) ? S_RELEASE : S_IDLE;
    } else {
      delayCounter--;
    }
  } else if(state == S_RELEASE) {
    state = (digitalRead(PIN_IN_LONG) == HIGH || digitalRead(PIN_IN_SHORT) == HIGH) ? S_RELEASE : S_IDLE;
  }
  delay(POLL_TIME_MS);
}
