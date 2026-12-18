#include "TFT_eSPI.h"
TFT_eSPI tft;
TFT_eSprite sprite=TFT_eSprite(&tft);
int estado=0, estant=-1, gesto=0, x=120, gestor=0, rival=0, ganar=0;
unsigned long iniciocuenta=0;

String nombreg(int g){
  switch(g){
    case 0:
      return "PAPEL";
    case 1:
      return "PIEDRA";
    case 2:
      return "TIJERA";
    default:
      return "?";
  }
}

void dibujarCuenta(){
  sprite.fillSprite(TFT_BLACK);
  int seg=3-(millis()-iniciocuenta)/1000;
  if(seg>0){
    sprite.setTextSize(8);
    sprite.drawCentreString(String(seg),160,80,1);
  }
  else{
    sprite.setTextSize(6);
    sprite.drawCentreString("YA",160,90,1);
  }
  sprite.pushSprite(0,0);
}

void dibujarResultado(){
  sprite.fillSprite(TFT_BLACK);
  sprite.setTextSize(2);
  sprite.drawString("TU:",10,10);
  sprite.drawString(nombreg(gestor),90,10);
  sprite.drawString("IA:",10,40);
  sprite.drawString(nombreg(rival),90,40);

  if(ganar==1){
    sprite.drawCentreString("GANASTE",160,80,1);
  }
  else if(ganar==0){
    sprite.drawCentreString("PERDISTE",160,80,1);
  }
  else{
    sprite.drawCentreString("EMPATE",160,80,1);
  }

  sprite.fillRect(0,170,70,50,TFT_GREEN);
  sprite.fillRect(250,170,70,50,TFT_RED);
  sprite.setTextColor(TFT_BLACK);
  sprite.drawString("JUGAR",5,185);
  sprite.drawString("SALIR",255,185);
  sprite.setTextColor(TFT_WHITE);
  int cursorX=map(x,0,240,320,0);
  sprite.fillCircle(cursorX,190,10,TFT_WHITE);
  sprite.pushSprite(0,0);
}

void setup() {
  tft.begin();
  tft.setRotation(3);
  sprite.createSprite(320,240);
  sprite.fillSprite(TFT_BLACK);
  sprite.setTextColor(TFT_WHITE);
  Serial.begin(115200);
  Serial1.begin(115200);
}

void loop() {

  while(Serial1.available()){
    int dato=Serial1.read();
    switch(dato){
      case 1:
        estado=1;

        if(estant!=1){
          iniciocuenta=millis();
          estant=1;
        }
        break;

      case 2:
        while(Serial1.available()<3);
        gestor=Serial1.read();
        rival=Serial1.read();
        ganar=Serial1.read();
        estado=2;
        estant=2;

        break;

      case 3:
        estado=3;
        estant=3;
        break;

      case 255:
        while(Serial1.available()<2);
        gesto=Serial1.read();
        x=Serial1.read();
        break;
    }
  }

  switch(estado){
    case 1:
      dibujarCuenta();
      break;

    case 3:
      dibujarResultado();
      break;
  }
}