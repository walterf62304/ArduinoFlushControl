#define PIN_IN_LONG    0
#define PIN_OUT_LONG   1
#define PIN_IN_SHORT   2                                                                                                                                                          
#define PIN_OUT_SHORT  4
#define PIN_IN_RSV01   3
#define PIN_IN_RSV02   5 
#define LOCK_DELAY_MS  5000
#define POLL_TIME_MS   100
#define PULSE_WIDTH_MS 1000

enum Status { S_IDLE, S_LOCKED, S_RELEASE };

void setup() {
  // initialize GPIOs
  pinMode(PIN_IN_LONG , INPUT_PULLUP);
  pinMode(PIN_IN_SHORT, INPUT_PULLUP);
  pinMode(PIN_OUT_LONG , OUTPUT);
  pinMode(PIN_OUT_SHORT, OUTPUT);
  pinMode(PIN_IN_RSV01 , INPUT);
  pinMode(PIN_IN_RSV02 , INPUT);
  digitalWrite(PIN_OUT_LONG, LOW);
  digitalWrite(PIN_OUT_SHORT, LOW);
}

void loop() {
  static enum Status state = S_IDLE;
  static int  delayCounter = 1;
  
  // simple stae machine to handle output pins
  if(state == S_IDLE) {
    if(digitalRead(PIN_IN_LONG) == HIGH) {
      // button for long pulse pressed
      digitalWrite(PIN_OUT_LONG, HIGH);
      delay(PULSE_WIDTH_MS);
      digitalWrite(PIN_OUT_LONG, LOW);
      delayCounter = LOCK_DELAY_MS / POLL_TIME_MS;
      state = S_LOCKED;
    } else if(digitalRead(PIN_IN_SHORT) == HIGH) {
      // button for short pulse pressed
      digitalWrite(PIN_OUT_SHORT, HIGH);
      delay(PULSE_WIDTH_MS);
      digitalWrite(PIN_OUT_SHORT, LOW);
      delayCounter = LOCK_DELAY_MS / POLL_TIME_MS;
      state = S_LOCKED;
    }
  } else if(state == S_LOCKED) {
    // the buttons are blocked for furtheer 5 seconds
    if(delayCounter == 0) {
      state = (digitalRead(PIN_IN_LONG) == HIGH || digitalRead(PIN_IN_SHORT) == HIGH) ? S_RELEASE : S_IDLE;
    } else {
      delayCounter--;
    }
  } else if(state == S_RELEASE) {
    // wait until both input signals are low
    state = (digitalRead(PIN_IN_LONG) == HIGH || digitalRead(PIN_IN_SHORT) == HIGH) ? S_RELEASE : S_IDLE;
  }
  delay(POLL_TIME_MS);
}
