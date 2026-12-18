#include "TFT_eSPI.h"
TFT_eSPI tft;
TFT_eSprite sprite = TFT_eSprite(&tft);
int i, j, r, g, b, vi, vj, a=0;
bool bA, bB, bC, pA=1, pB=1, pC=1, pausa=0;
void setup() {
    randomSeed(micros());
    tft.begin();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);
    sprite.createSprite(320, 240);
    sprite.fillSprite(TFT_BLACK);
    pinMode(WIO_KEY_A, INPUT_PULLUP);
    pinMode(WIO_KEY_B, INPUT_PULLUP);
    pinMode(WIO_KEY_C, INPUT_PULLUP);
    pinMode(WIO_5S_PRESS, INPUT_PULLUP);
}

void rebotar(int *a){
  if (digitalRead(WIO_5S_PRESS) == LOW) {
    *a=0;
    pausa=0;
    sprite.fillSprite(TFT_BLACK);
    sprite.pushSprite(0,0);
    return;
}
  bA=digitalRead(WIO_KEY_C);
  bB=digitalRead(WIO_KEY_B);
  bC=digitalRead(WIO_KEY_A);

  if (bA==LOW && pausa==0) {
    if(vi>0){
      vi--;
    }
    else if(vi<0){
      vi++;
    }
    if(vj>0){
      vj--;
    }
    else if(vj<0){
      vj++;
    }
  }
  else if (bB==LOW && pB==HIGH) {
    pausa=!pausa;
  }
  else if (bC==LOW && pausa==0) {
    if(vi>0){
      vi++;
    }
    else{
      vi--;
    }
    if(vj>0){
      vj++;
    }
    else{
      vj--;
    }
  }
  if(*a==0){
    r=random(0, 255);
    g=random(0, 255);
    b=random(0, 255);
    i=random(30, 290);
    j=random(30, 210);
    vi=random(1,6);
    vj=random(1,6);
    *a=1;
  }
  if(pausa==0){
    sprite.fillSprite(TFT_BLACK);
    i+=vi;
    j+=vj;

    if(i>=290 || i<=30){
      r=random(0, 255);
      g=random(0, 255);
      b=random(0, 255);
      vi=-vi;
    }
    if(j>=210 || j<=30){
      r=random(0, 255);
      g=random(0, 255);
      b=random(0, 255);
      vj=-vj;
    }
    sprite.fillCircle(i,j,30,sprite.color565(r,g,b));
    sprite.pushSprite(0,0);
  }
  //pA=bA;
  pB=bB;
  //pC=bC;
}
void loop() {
  rebotar(&a);
}