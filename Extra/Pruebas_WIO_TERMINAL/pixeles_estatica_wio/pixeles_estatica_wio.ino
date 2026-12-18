#include"TFT_eSPI.h"
TFT_eSPI tft;
int i=0, j=0, r, g, b;
void setup() {
    tft.begin();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK); 
    
}
void loop() {
  if(j==240){
    j=0;
  }
  r=random(0, 255);
  g=random(0, 255);
  b=random(0, 255);
  for(i=0; i<=320; i++){
    tft.drawPixel(i, j, tft.color565(r,g,b));
    delayMicroseconds(100);
  }
  j++;
  r=random(0, 255);
  g=random(0, 255);
  b=random(0, 255);
  for(i=320; i>=0; i--){
    tft.drawPixel(i, j, tft.color565(r,g,b));
    delayMicroseconds(100);
  }
  j++;
}