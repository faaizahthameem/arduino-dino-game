# 🦖 Arduino Dino Game

A jumping game on a 16x2 LCD, controlled with one button. Dodge the cactuses, and it speeds up as you score.

```
+----------------+
| D          12  |   <- jumping
|      #       # |   <- cactuses
+----------------+
```

## Features

- Custom dino and cactus drawn pixel by pixel
- Gets faster with every cactus you clear
- Random gaps, so every run is different
- Shows your best score when you crash
- Optional sound effects

## Parts

- Arduino Uno (or compatible)
- 16x2 LCD and a potentiometer for contrast
- Push button
- Passive buzzer (optional)

## Wiring

| Part | Connects to |
|---|---|
| LCD VSS, RW, K | GND |
| LCD VDD, A | 5V |
| LCD V0 | Middle leg of the potentiometer |
| LCD RS, E | 7, 8 |
| LCD D4, D5, D6, D7 | 9, 10, 11, 12 |
| Potentiometer side legs | 5V and GND |
| Button | 2 and GND |
| Buzzer +, - | 4 and GND |

## Run it

1. Open `dino_game/dino_game.ino` in the Arduino IDE.
2. Choose your board and port under **Tools**.
3. Click **Upload**.
4. Press the button to start, and press it again to jump.

If the screen is blank, turn the potentiometer slowly until the text appears.

## How it works

The bottom row is a list of 16 spaces. On every step, each cactus moves one space left. A jump lifts the dino to the top row for a few steps. If a cactus reaches the dino while it is on the ground, the game ends.

The button uses the Uno's internal pull-up resistor, so it reads `LOW` when pressed. Timing uses `millis()` instead of `delay()`, so the game can catch a button press between steps.

## Make it harder

| Change this | What it does |
|---|---|
| `stepTime = 220` | Starting speed. Lower is faster |
| `random(7, 13)` | Gap between cactuses. Lower is closer |
| `airSteps = 4` | How long a jump lasts |
