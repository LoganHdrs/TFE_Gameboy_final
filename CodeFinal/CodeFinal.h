#ifndef CodeFinal_H
#define CodeFinal_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "driver/i2s.h"

// ========= PINS =========
#define BP1 16
#define BP2 17
#define BP3 18
#define BP4 46
#define BP5 7

#define I2S_DOUT 38
#define I2S_BCLK 37
#define I2S_LRC  36

// ========= JOYSTICK =========
#define JOY_X_PIN 5
#define JOY_Y_PIN 6

// ========= PARAMETRES AUDIO =========
#define SAMPLE_RATE 22050
#define FREQ_BEEP   440
#define AMP_BEEP    8000

// ========= VARIABLES PARTAGEES =========
extern int xJoy;
extern int yJoy;

extern TFT_eSPI tft;
extern int L;
extern int H;

extern byte mode;

// ========= FONCTIONS =========
void BarChargement500ms();
void Menu();

void i2s_init_simple();
void beep_A4_50ms();

void InitSpace();
void TitreSpace();
void FondSpace();
void SpaceInvaders();

#endif