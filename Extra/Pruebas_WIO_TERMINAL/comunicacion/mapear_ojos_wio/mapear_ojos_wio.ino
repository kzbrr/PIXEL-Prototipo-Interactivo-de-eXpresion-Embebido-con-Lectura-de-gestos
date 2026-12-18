//Codigo pedido a Claude Code
#include "TFT_eSPI.h"

TFT_eSPI tft;
TFT_eSprite sprite = TFT_eSprite(&tft);

int x = 0;
int y = 0;

void setup() {
  tft.begin();
  tft.setRotation(3);
  sprite.createSprite(320, 240);
  sprite.setTextColor(TFT_WHITE);
  sprite.setTextSize(4);

  // Abre el puerto por donde llegan los datos (misma velocidad que el XIAO)
  Serial1.begin(115200);
}

void loop() {
  bool hayNuevo = false;

  // Mientras haya al menos 3 bytes esperando (un paquete completo)...
  while (Serial1.available() >= 3) {
    if (Serial1.read() == 255) {// ¿es la marca de inicio?
      x = Serial1.read();// el siguiente byte es x
      y = Serial1.read();// y el siguiente es y
      hayNuevo = true;
    }
  }

  // Solo redibuja si llegó algo nuevo
  if (hayNuevo) {
    sprite.fillSprite(TFT_BLACK);
    sprite.drawString("X: " + String(x), 0, 40);
    sprite.drawString("Y: " + String(y), 0, 100);
    sprite.pushSprite(0, 0);
  }
}