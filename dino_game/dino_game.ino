#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
const int buttonPin = 2;
const int buzzerPin = 4;   // optional

byte dinoPic[8]   = {B00111, B00101, B00111, B10110, B11111, B01110, B01010, B01010};
byte cactusPic[8] = {B00100, B00101, B10101, B10111, B11100, B00100, B00100, B00100};

const int dinoCol = 1;
bool cactus[16];
int airSteps, gap, stepTime;
int score;
int best = 0;
bool lastPressed = false;
unsigned long lastStep;

// true only at the moment the button goes down
bool justPressed() {
  bool pressed = digitalRead(buttonPin) == LOW;
  bool result = pressed && !lastPressed;
  if (pressed != lastPressed) delay(5);
  lastPressed = pressed;
  return result;
}

void waitForPress() {
  while (!justPressed()) { }
}

void draw() {
  // top row: dino if jumping, score on the right
  lcd.setCursor(0, 0);
  for (int i = 0; i < 12; i++) {
    if (i == dinoCol && airSteps > 0) lcd.write(byte(0));
    else lcd.print(" ");
  }
  lcd.print(score);
  // bottom row: cactuses, and dino if running
  lcd.setCursor(0, 1);
  for (int i = 0; i < 16; i++) {
    if (i == dinoCol && airSteps == 0) lcd.write(byte(0));
    else if (cactus[i]) lcd.write(byte(1));
    else lcd.print(" ");
  }
}

void startGame() {
  for (int i = 0; i < 16; i++) cactus[i] = false;
  airSteps = 0;
  gap = 3;
  stepTime = 220;
  score = 0;
  lcd.clear();
  draw();
  lastStep = millis();
}

void gameOver() {
  tone(buzzerPin, 200, 400);
  if (score > best) best = score;
  delay(800);
  lcd.clear();
  lcd.print("GAME OVER  ");
  lcd.print(score);
  lcd.setCursor(0, 1);
  lcd.print("Best: ");
  lcd.print(best);
  delay(700);
  waitForPress();
  startGame();
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  lcd.begin(16, 2);
  lcd.createChar(0, dinoPic);
  lcd.createChar(1, cactusPic);
  lcd.clear();
  lcd.print("DINO GAME");
  lcd.setCursor(0, 1);
  lcd.print("Press to start");
  waitForPress();
  randomSeed(micros());
  startGame();
}

void loop() {
  // jump
  if (justPressed() && airSteps == 0) {
    airSteps = 4;
    tone(buzzerPin, 800, 80);
    draw();
  }

  if (millis() - lastStep < (unsigned long)stepTime) return;
  lastStep = millis();

  // move every cactus one space left
  for (int i = 0; i < 15; i++) cactus[i] = cactus[i + 1];
  cactus[15] = false;
  gap--;
  if (gap <= 0) {
    cactus[15] = true;
    gap = random(7, 13);
  }

  if (airSteps > 0) airSteps--;
  draw();

  if (cactus[dinoCol]) {
    if (airSteps == 0) {
      gameOver();
      return;
    }
    score++;
    if (stepTime > 110) stepTime -= 5;   // speed up
  }
}
