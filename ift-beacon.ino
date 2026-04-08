// =========================
// PINS
// =========================
const int buzzer = A0;
const int buttonPins[3] = { A1, A2, A3 };
const int greenLED = A4;
const int redLED = A5;

// =========================
// TONES
// =========================
const int sequenceTones[3] = { 262, 294, 330 };
const int playerTones[3] = { 523, 587, 659 };
const int failTone = 150; // <-- ADD THIS

// =========================
// GAME CONFIG
// =========================
const int maxSequence = 5; //CHANGE THIS TO MODIFY DIFFICULTY!!!
int sequence[maxSequence];
int sequenceLength = 1;

// Speed
float speedMultiplier = 1.0;

// Excess deny window
const int excessWait = 500;

// =========================
// SETUP
// =========================
void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);

  randomSeed(analogRead(A6) + millis());
}

// =========================
// MAIN LOOP
// =========================
void loop() {

  // =========================
  // WIN CONDITION
  // =========================
  if (sequenceLength > maxSequence) {
    digitalWrite(greenLED, HIGH);

    // win chime
    tone(buzzer, 800, 150);
    delay(200);
    tone(buzzer, 1000, 150);
    delay(200);
    tone(buzzer, 1200, 300);
    delay(400);

    noTone(buzzer);

    while (true)
      ;
  }

  //generate new seq
  sequence[sequenceLength - 1] = random(0, 3);

  //play seq
  for (int i = 0; i < sequenceLength; i++) {
    int d = 400 * speedMultiplier;
    tone(buzzer, sequenceTones[sequence[i]], d);
    delay(d + 100 * speedMultiplier);
  }

  //provide player input
  if (!getPlayerInput()) {
    delay(1000);
    resetGame();
    return;
  }

  // =========================
  // EXCESS DENY (prevents ppl from spamming instead of counting)
  // =========================
  unsigned long start = millis();
  while (millis() - start < excessWait) {
    for (int i = 0; i < 3; i++) {
      if (digitalRead(buttonPins[i]) == LOW) {

        // FAIL: play while held + red LED
        analogWrite(redLED, 128);  // half brightness
        tone(buzzer, failTone);
        while (digitalRead(buttonPins[i]) == LOW)
          ;
        noTone(buzzer);
        analogWrite(redLED, 0);  // off

        delay(50);
        delay(1000);
        resetGame();
        return;
      }
    }
  }

  // =========================
  // SUCCESS
  // =========================
  analogWrite(greenLED, 128);  // half brightness
  tone(buzzer, 1000, 200);
  delay(250);
  analogWrite(greenLED, 0);  // off

  if (sequenceLength < maxSequence) {
    sequenceLength++;
    speedMultiplier *= 0.95; //CHANGE THIS TO TWEAK HOW FAST GAME SPEEDS UP! MAX 1 MIN 0, HIGHER IS SLOWER, SMALLER IS FASTER!!!
  } else {
    sequenceLength++;
  }

  delay(200);
}

// =========================
// PLAYER INPUT
// =========================
bool getPlayerInput() {
  for (int i = 0; i < sequenceLength; i++) {

    int pressed = waitForButton(5000);

    //timeout fail
    if (pressed == -1) {
      digitalWrite(redLED, HIGH);
      tone(buzzer, failTone);
      delay(400);
      noTone(buzzer);
      digitalWrite(redLED, LOW);
      return false;
    }

    //button fail
    if (pressed != sequence[i]) {
      digitalWrite(redLED, HIGH);
      tone(buzzer, failTone);
      while (digitalRead(buttonPins[pressed]) == LOW)
        ;
      noTone(buzzer);
      digitalWrite(redLED, LOW);
      delay(50);
      return false;
    }

    //button correct!
    tone(buzzer, playerTones[pressed]);
    while (digitalRead(buttonPins[pressed]) == LOW)
      ;
    noTone(buzzer);
    delay(50);
  }
  return true;
}

// =========================
// WAIT FOR BUTTON
// =========================
int waitForButton(int maxWait) {
  unsigned long start = millis();
  while (millis() - start < maxWait) {
    for (int i = 0; i < 3; i++) {
      if (digitalRead(buttonPins[i]) == LOW) {
        return i;
      }
    }
  }
  return -1;
}

// =========================
// RESET
// =========================
void resetGame() {
  sequenceLength = 1;
  speedMultiplier = 1.0;
}


