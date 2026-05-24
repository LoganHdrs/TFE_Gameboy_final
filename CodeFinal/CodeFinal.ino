#include "CodeFinal.h"

TFT_eSPI tft = TFT_eSPI();

int L = 0;
int H = 0;

byte mode = 0;

void setup() {
  pinMode(BP1, INPUT);
  pinMode(BP2, INPUT);
  pinMode(BP3, INPUT);
  pinMode(BP4, INPUT);
  pinMode(BP5, INPUT);

  Serial.begin(115200);

  tft.init();
  tft.setRotation(2);
  L = tft.width();
  H = tft.height();

  i2s_init_simple();

  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(90, 180);
  tft.print("GameBoy");

  tft.setTextSize(2);
  tft.setCursor(105, 230);
  tft.print("par Logan");

  beep_A4_50ms();
  BarChargement500ms();
  Menu();
}

void loop() {
  xJoy = analogRead(JOY_X_PIN);
  yJoy = analogRead(JOY_Y_PIN);

  if (mode == 0) {
    if (digitalRead(BP1) == 1) {
      mode = 1;
      InitSpace();
      TitreSpace();
      FondSpace();

      while (digitalRead(BP1) == 1 || digitalRead(BP2) == 1 || digitalRead(BP3) == 1 || digitalRead(BP4) == 1) {
        delay(10);
      }

      return;
    }

    if (digitalRead(BP2) == 1) {
      mode = 2;
      tft.fillScreen(TFT_BLACK);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setTextSize(2);
      tft.setCursor(70, 220);
      tft.print("Snake");

      while (digitalRead(BP1) == 1 || digitalRead(BP2) == 1 || digitalRead(BP3) == 1 || digitalRead(BP4) == 1) {
        delay(10);
      }

      return;
    }

    if (digitalRead(BP3) == 1) {
      mode = 3;
      tft.fillScreen(TFT_BLACK);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setTextSize(2);
      tft.setCursor(60, 220);
      tft.print("Tetrice");

      while (digitalRead(BP1) == 1 || digitalRead(BP2) == 1 || digitalRead(BP3) == 1 || digitalRead(BP4) == 1) {
        delay(10);
      }

      return;
    }
  }

  if (mode == 1) {
    SpaceInvaders();
    return;
  }

  if (mode == 2 || mode == 3) {
    if (digitalRead(BP4) == 1) {
      mode = 0;
      Menu();

      while (digitalRead(BP1) == 1 || digitalRead(BP2) == 1 || digitalRead(BP3) == 1 || digitalRead(BP4) == 1) {
        delay(10);
      }

      return;
    }
  }
}