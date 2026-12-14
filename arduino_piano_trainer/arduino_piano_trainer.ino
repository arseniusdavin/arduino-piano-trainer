// Arduino piano with a memory game.
// The keys sit on three analog pins through resistor ladders, so 25 keys need only 3 pins.

const int KEY_PINS[3] = { A3, A4, A5 };
const int KEYS_ON_PIN[3] = { 8, 8, 9 };
const int SPEAKER = 8;
const int MODE_BUTTONS[3] = { 2, 3, 4 };   // easy, medium, hard
const int MODE_NOTES[3] = { 8, 16, 25 };   // how many notes each level uses
const int RED_LED = 5;
const int GREEN_LED = 6;
const int ROUND_LENGTH = 4;

const int FREQUENCY[25] = {
  262, 278, 294, 312, 330, 349, 371, 392,
  416, 440, 467, 493, 523, 554, 587, 622,
  660, 698, 739, 783, 830, 880, 932, 987, 1046
};

// A key is pressed when the reading is below its limit. No key reads close to 1023.
const int KEY_LIMIT[9] = { 50, 150, 300, 450, 650, 800, 900, 960, 1000 };

// Returns the pressed key (0 to 24), or -1 when no key is pressed.
int readKey() {
  int firstKey = 0;
  for (int pin = 0; pin < 3; pin++) {
    int value = analogRead(KEY_PINS[pin]);
    for (int i = 0; i < KEYS_ON_PIN[pin]; i++) {
      if (value < KEY_LIMIT[i]) return firstKey + i;
    }
    firstKey += KEYS_ON_PIN[pin];
  }
  return -1;
}

// Waits for a full key press and returns the key.
int waitForKey() {
  while (readKey() != -1) delay(5);
  int key = -1;
  while (key == -1) {
    key = readKey();
    if (key == -1) continue;
    delay(20);
    if (readKey() != key) key = -1;  // ignore contact bounce
  }
  return key;
}

void blink(int led) {
  digitalWrite(led, HIGH);
  delay(200);
  digitalWrite(led, LOW);
}

void playRound(int noteCount) {
  int notes[ROUND_LENGTH];
  randomSeed(micros());
  for (int i = 0; i < ROUND_LENGTH; i++) {
    notes[i] = random(noteCount);
    tone(SPEAKER, FREQUENCY[notes[i]], 300);
    delay(500);
  }
  for (int i = 0; i < ROUND_LENGTH; i++) {
    int key = waitForKey();
    tone(SPEAKER, FREQUENCY[key], 200);
    blink(key == notes[i] ? GREEN_LED : RED_LED);
  }
}

void setup() {
  for (int pin : MODE_BUTTONS) pinMode(pin, INPUT_PULLUP);
  pinMode(SPEAKER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
}

void loop() {
  for (int mode = 0; mode < 3; mode++) {
    if (digitalRead(MODE_BUTTONS[mode]) == LOW) {
      playRound(MODE_NOTES[mode]);
      return;
    }
  }
  int key = readKey();
  if (key != -1) tone(SPEAKER, FREQUENCY[key], 60);
}
