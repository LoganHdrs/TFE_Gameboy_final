#include "CodeFinal.h"

int xJoy = 0;
int yJoy = 0;

// ======== Affichage ========

void BarChargement500ms() {
  int largeurBarre = L - 80;
  int hauteurBarre = 18;
  int positionX = 40;
  int positionY = H - 60;

  int largeurInterieure = 0;
  int hauteurInterieure = 0;
  int largeurRemplissage = 0;

  tft.drawRoundRect(positionX, positionY, largeurBarre, hauteurBarre, 6, TFT_WHITE);

  largeurInterieure = largeurBarre - 2;
  hauteurInterieure = hauteurBarre - 2;

  for (byte etape = 1; etape <= 10; etape++) {
    largeurRemplissage = (largeurInterieure * etape) / 10;
    tft.fillRoundRect(positionX + 1, positionY + 1, largeurRemplissage, hauteurInterieure, 5, TFT_WHITE);
    delay(50);
  }
}

void Menu() {
  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_WHITE);

  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(2);

  tft.setTextColor(TFT_MAGENTA, TFT_BLACK);
  tft.setCursor(40, 10);
  tft.print("Choisissez un jeu");

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(20, 60);
  tft.print("BP1 = Space Invaders");

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(20, 90);
  tft.print("BP2 = Snake");

  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setCursor(20, 120);
  tft.print("BP3 = Tetrice");

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(20, 150);
  tft.print("BP4 = retour menu");
}

// ======== I2S ========

void i2s_init_simple() {
  i2s_config_t cfg = {};
  cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  cfg.sample_rate = SAMPLE_RATE;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
  cfg.communication_format = I2S_COMM_FORMAT_I2S;
  cfg.dma_buf_count = 8;
  cfg.dma_buf_len = 256;
  cfg.tx_desc_auto_clear = true;

  i2s_pin_config_t pins = {};
  pins.bck_io_num = I2S_BCLK;
  pins.ws_io_num = I2S_LRC;
  pins.data_out_num = I2S_DOUT;
  pins.data_in_num = I2S_PIN_NO_CHANGE;

  i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
  i2s_set_pin(I2S_NUM_0, &pins);
  i2s_zero_dma_buffer(I2S_NUM_0);
}

void beep_A4_50ms() {
  int dureeMs;
  int nombreEchantillons;
  int demiPeriode;
  int compteurDemiPeriode;
  int i;

  int16_t valeur;
  int16_t echantillonG;
  size_t octetsEcrits;

  dureeMs = 50;
  nombreEchantillons = (SAMPLE_RATE * dureeMs) / 1000;
  demiPeriode = SAMPLE_RATE / (2 * FREQ_BEEP);

  valeur = AMP_BEEP;
  compteurDemiPeriode = 0;

  for (i = 0; i < nombreEchantillons; i++) {
    echantillonG = valeur;
    i2s_write(I2S_NUM_0, &echantillonG, 2, &octetsEcrits, portMAX_DELAY);

    compteurDemiPeriode++;

    if (compteurDemiPeriode >= demiPeriode) {
      compteurDemiPeriode = 0;

      if (valeur > 0) {
        valeur = -AMP_BEEP;
      } else {
        valeur = AMP_BEEP;
      }
    }
  }

  echantillonG = 0;
  for (i = 0; i < 20; i++) {
    i2s_write(I2S_NUM_0, &echantillonG, 2, &octetsEcrits, portMAX_DELAY);
  }
}

// =====================================================
// SPACE INVADERS SIMPLE
// BP1 = tirer
// JOYSTICK horizontal = gauche / droite
// BP4 = retour menu
// Sans ancien_canon_x
// =====================================================

int canon_x = 160;
int canon_y = 430;

int cible_x = 160;
int cible_y = 80;
int cible_r = 12;

int score_space = 0;
int ancien_score_space = -1;

void TitreSpace() {
  tft.fillScreen(TFT_BLACK);

  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(3);
  tft.drawString("SPACE", L / 2, H / 2 - 25);
  tft.drawString("INVADERS", L / 2, H / 2 + 20);

  delay(800);
}

void InitSpace() {
  canon_x = L / 2;
  canon_y = H - 40;

  cible_x = L / 2;
  cible_y = 80;
  cible_r = 12;

  score_space = 0;
  ancien_score_space = -1;
}

void PosCible() {
  if (cible_x == 60) {
    cible_x = 140;
  } else if (cible_x == 140) {
    cible_x = 220;
  } else if (cible_x == 220) {
    cible_x = 300;
  } else {
    cible_x = 60;
  }
}

void HUDspace() {
  if (score_space != ancien_score_space) {
    tft.fillRect(0, 0, L, 30, TFT_BLACK);

    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);

    tft.setCursor(10, 10);
    tft.print("Score : ");
    tft.print(score_space);

    tft.setCursor(L - 120, 10);
    tft.print("BP4 Menu");

    ancien_score_space = score_space;
  }
}

void refreshZone() {
  tft.fillRect(0, 31, L, H - 31, TFT_BLACK);
}

void CibleSpace() {
  tft.fillCircle(cible_x, cible_y, cible_r, TFT_RED);
}

void CanonSpace() {
  tft.fillTriangle(
    canon_x, canon_y - 20,
    canon_x - 15, canon_y,
    canon_x + 15, canon_y,
    TFT_GREEN);
}

void JeuSpace() {
  refreshZone();
  CibleSpace();
  CanonSpace();
}

void FondSpace() {
  tft.fillScreen(TFT_BLACK);
  HUDspace();
  JeuSpace();
}

void TirerSpace() {
  tft.drawLine(canon_x, canon_y - 20, canon_x, 30, TFT_CYAN);
  delay(40);
  tft.drawLine(canon_x, canon_y - 20, canon_x, 30, TFT_BLACK);

  if (canon_x >= (cible_x - cible_r) && canon_x <= (cible_x + cible_r)) {
    score_space = score_space + 1;
    beep_A4_50ms();

    tft.fillScreen(TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextSize(3);
    tft.drawString("BRAVO !", L / 2, H / 2);
    delay(400);

    PosCible();
    FondSpace();
    return;
  }

  JeuSpace();
}

void SpaceInvaders() {
  bool canon_a_bouge = false;

  if (digitalRead(BP4) == 1) {
    mode = 0;
    Menu();

    while (digitalRead(BP1) == 1 || digitalRead(BP2) == 1 || digitalRead(BP3) == 1 || digitalRead(BP4) == 1) {
      delay(10);
    }

    return;
  }

  // joystick horizontal
  if (yJoy < 1500) {
    canon_x = canon_x - 10;
    canon_a_bouge = true;
  }

  if (yJoy > 2500) {
    canon_x = canon_x + 10;
    canon_a_bouge = true;
  }

  if (canon_x < 20) {
    canon_x = 20;
  }

  if (canon_x > (L - 20)) {
    canon_x = L - 20;
  }

  if (canon_a_bouge == true) {
    JeuSpace();
  }

  HUDspace();
  if (digitalRead(BP1) == 1) {
    TirerSpace();
    return;
  }

  return;
}

delay(10);
}