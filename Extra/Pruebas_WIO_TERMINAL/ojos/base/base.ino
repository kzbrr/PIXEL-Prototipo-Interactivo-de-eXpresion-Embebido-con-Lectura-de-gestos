#include "TFT_eSPI.h"

TFT_eSPI tft;
TFT_eSprite sprite=TFT_eSprite(&tft);

float miradaX=0;
float miradaY=0;
float objetivoX=0;
float objetivoY=0;

unsigned long ultimoCambio=0;
unsigned long siguienteCambio=0;
unsigned long inicioExpresion=0;
unsigned long ultimoClick=0;

int expresion=0;//0 normal 1 feliz 2 parpadeo
int modoJoystick=0;//0 auto 1 joystick
int colores=0;

bool comp=false;

uint16_t colorOjos=TFT_BLUE;

void cambiarColor(uint16_t &colorOjos){

  if(digitalRead(WIO_KEY_B)==LOW && comp==false){
    colores+=1;

    switch(colores){
      case 1:
        colorOjos=TFT_BLUE;
        break;

      case 2:
        colorOjos=TFT_RED;
        break;

      case 3:
        colorOjos=TFT_GREEN;
        break;
    }

    if(colores>2){
      colores=0;
    }

    comp=true;
  }

  if(digitalRead(WIO_KEY_B)==HIGH){
    comp=false;
  }
}

void dibujarOjoNormal(int cx,int cy,float miradaX,float miradaY,bool feliz,bool cerrado,uint16_t color){

  if(cerrado){
    sprite.drawLine(cx-34,cy,cx-23,cy+4,color);
    sprite.drawLine(cx-23,cy+4,cx-11,cy+6,color);
    sprite.drawLine(cx-11,cy+6,cx,cy+7,color);
    sprite.drawLine(cx,cy+7,cx+11,cy+6,color);
    sprite.drawLine(cx+11,cy+6,cx+23,cy+4,color);
    sprite.drawLine(cx+23,cy+4,cx+34,cy,color);
    return;
  }

  if(feliz){
    sprite.drawLine(cx-34,cy+6,cx-24,cy-3,color);
    sprite.drawLine(cx-24,cy-3,cx-12,cy-8,color);
    sprite.drawLine(cx-12,cy-8,cx,cy-10,color);
    sprite.drawLine(cx,cy-10,cx+12,cy-8,color);
    sprite.drawLine(cx+12,cy-8,cx+24,cy-3,color);
    sprite.drawLine(cx+24,cy-3,cx+34,cy+6,color);
    return;
  }

  sprite.fillEllipse(cx,cy,42,48,color);

  float movimientoX=miradaX*0.67;
  float movimientoY=miradaY*0.75;

  if(movimientoX>8){
    movimientoX=8;
  }

  if(movimientoX<-8){
    movimientoX=-8;
  }

  if(movimientoY>6){
    movimientoY=6;
  }

  if(movimientoY<-6){
    movimientoY=-6;
  }

  float pupilaX=cx+movimientoX;
  float pupilaY=cy+movimientoY;

  sprite.fillEllipse(pupilaX,pupilaY,25,32,TFT_BLACK);
  sprite.fillCircle(pupilaX-8,pupilaY-12,5,TFT_WHITE);
}

void dibujarBocaNormal(){

  sprite.drawLine(137,188,145,194,TFT_WHITE);
  sprite.drawLine(145,194,153,197,TFT_WHITE);
  sprite.drawLine(153,197,160,198,TFT_WHITE);
  sprite.drawLine(160,198,167,197,TFT_WHITE);
  sprite.drawLine(167,197,175,194,TFT_WHITE);
  sprite.drawLine(175,194,183,188,TFT_WHITE);
}

void dibujarCaraNormal(){

  sprite.fillSprite(TFT_BLACK);

  bool feliz=false;
  bool cerrado=false;

  if(expresion==1){
    feliz=true;
  }

  if(expresion==2){
    cerrado=true;
  }

  dibujarOjoNormal(71,116,miradaX,miradaY,feliz,cerrado,colorOjos);
  dibujarOjoNormal(249,116,miradaX,miradaY,feliz,cerrado,colorOjos);

  dibujarBocaNormal();
}

void dibujarOjos(){

  dibujarCaraNormal();
  sprite.pushSprite(0,0);
}

void nuevaMirada(){

  int direccion=random(0,5);

  switch(direccion){

    case 0:
      objetivoX=-12;
      objetivoY=0;
      break;

    case 1:
      objetivoX=12;
      objetivoY=0;
      break;

    case 2:
      objetivoX=0;
      objetivoY=-8;
      break;

    case 3:
      objetivoX=0;
      objetivoY=8;
      break;

    case 4:
      objetivoX=0;
      objetivoY=0;
      break;
  }

  siguienteCambio=random(1000,2500);
  ultimoCambio=millis();
}

void leerBotonA(){

  if(digitalRead(WIO_KEY_A)==LOW){
    if(millis()-ultimoClick>300){
      modoJoystick=!modoJoystick;
      ultimoClick=millis();
      if(modoJoystick==1){
        objetivoX=0;
        objetivoY=0;
      }
    }
  }
}

void controlarJoystick(){

  if(digitalRead(WIO_5S_LEFT)==LOW){
    objetivoX=-12;
    objetivoY=0;
  }

  else if(digitalRead(WIO_5S_RIGHT)==LOW){
    objetivoX=12;
    objetivoY=0;
  }

  else if(digitalRead(WIO_5S_UP)==LOW){
    objetivoX=0;
    objetivoY=-8;
  }

  else if(digitalRead(WIO_5S_DOWN)==LOW){
    objetivoX=0;
    objetivoY=8;
  }

  else{
    objetivoX=0;
    objetivoY=0;
  }
}

void actualizarParpadeo(unsigned long ahora){

  unsigned long tiempo=ahora-inicioExpresion;
  if(tiempo>=random(60,110)){
    expresion=0;
  }
}

void setup(){

  randomSeed(micros());
  tft.begin();
  tft.setRotation(3);
  sprite.createSprite(320,240);

  pinMode(WIO_KEY_A,INPUT_PULLUP);
  pinMode(WIO_KEY_B,INPUT_PULLUP);

  pinMode(WIO_5S_UP,INPUT_PULLUP);
  pinMode(WIO_5S_DOWN,INPUT_PULLUP);
  pinMode(WIO_5S_LEFT,INPUT_PULLUP);
  pinMode(WIO_5S_RIGHT,INPUT_PULLUP);
  pinMode(WIO_5S_PRESS,INPUT_PULLUP);

  miradaX=0;
  miradaY=0;

  nuevaMirada();
}

void loop(){

  unsigned long ahora=millis();

  leerBotonA();
  cambiarColor(colorOjos);

  if(modoJoystick==0){

    miradaX+=(objetivoX-miradaX)*0.08;
    miradaY+=(objetivoY-miradaY)*0.08;

    if(ahora-ultimoCambio>=siguienteCambio){

      nuevaMirada();

      if(random(0,5)==0){
        expresion=1;
        inicioExpresion=ahora;
      }

      else if(random(0,3)==0){
        expresion=2;
        inicioExpresion=ahora;
      }

      else{
        expresion=0;
      }
    }

    if(expresion==1 && ahora-inicioExpresion>=1000){
      expresion=0;
    }

    if(expresion==2){
      actualizarParpadeo(ahora);
    }
  }

  else{

    controlarJoystick();
    expresion=0;
    miradaX+=(objetivoX-miradaX)*0.12;
    miradaY+=(objetivoY-miradaY)*0.12;
  }

  dibujarOjos();
}