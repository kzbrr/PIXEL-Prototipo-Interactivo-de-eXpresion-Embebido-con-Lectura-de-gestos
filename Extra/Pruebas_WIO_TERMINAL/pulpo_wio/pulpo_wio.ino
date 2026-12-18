#include <TFT_eSPI.h>
#include "pulpo0.h"
#include "pulpo1.h"
#include "pulpo2.h"
#include "pulpo3.h"
#include "pulpo4.h"
#include "pulpo5.h"
#include "pulpo6.h"
#include "pulpo7.h"

TFT_eSPI tft;
TFT_eSprite sprite=TFT_eSprite(&tft);
int umbral=300;
uint16_t fondo=TFT_BLACK;
int r, g, b;
const uint16_t* frames[]={pulpo0, pulpo1, pulpo2, pulpo3, pulpo4, pulpo5, pulpo6, pulpo7};
int frameActual=0;
unsigned long ultimoFrame=0;
unsigned long ultimoCambioColor=0;

// Dibuja el sprite ignorando el color magenta (0xF81F)
void dibujarPulpoTransparente(int x0, int y0, const uint16_t* img){
    for(int y=0; y<160; y++){
        for(int x=0; x<120; x++){
            uint16_t pixel=img[y*120+x];
            if(pixel!=0xF81F){
                sprite.drawPixel(x0+x, y0+y, pixel);
            }
        }
    }
}

void setup() {
  tft.begin();
  tft.setRotation(3);
  sprite.createSprite(320,240);
  sprite.fillSprite(TFT_BLACK);
  Serial.begin(115200);
  randomSeed(millis());
}

void loop() {
  int volumen=analogRead(WIO_MIC);
  Serial.println(volumen);

  if(volumen>umbral && millis()-ultimoCambioColor>300){
    ultimoCambioColor=millis();
    r=random(256);
    g=random(256);
    b=random(256);
    fondo=sprite.color565(r,g,b);
  }

  if(millis()-ultimoFrame>=100){
    ultimoFrame=millis();
    frameActual++;

    if(frameActual>=8){
      frameActual=0;
    }

    sprite.fillSprite(fondo);
    dibujarPulpoTransparente(100, 40, frames[frameActual]);
    sprite.pushSprite(0,0);
  }

}