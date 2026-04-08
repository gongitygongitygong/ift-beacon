// =========================
// PINS
// =========================
const int buzzer = A0;
const int buttonPins[3] = { A1, A2, A3 };

// =========================
// TONES
// =========================
const int sequenceTones[3] = { 262, 330, 392 };
const int playerTones[3] = { 523, 659, 784 };
const int failTone = 150;

// =========================
// GAME CONFIG
// =========================
const int maxSequence = 20;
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
  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  randomSeed(analogRead(A4) + millis());
}

// =========================
// MAIN LOOP
// =========================
void loop() {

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

        // FAIL: play while held
        tone(buzzer, failTone);
        while (digitalRead(buttonPins[i]) == LOW)
          ;
        noTone(buzzer);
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
  tone(buzzer, 1000, 200);
  delay(250);

  if (sequenceLength < maxSequence) {
    sequenceLength++;
    speedMultiplier *= 0.9;  //increase speed each round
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
      tone(buzzer, failTone);
      delay(400);
      noTone(buzzer);
      return false;
    }

    //button fail
    if (pressed != sequence[i]) {
      tone(buzzer, failTone);  // play while held
      while (digitalRead(buttonPins[pressed]) == LOW)
        ;
      noTone(buzzer);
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
