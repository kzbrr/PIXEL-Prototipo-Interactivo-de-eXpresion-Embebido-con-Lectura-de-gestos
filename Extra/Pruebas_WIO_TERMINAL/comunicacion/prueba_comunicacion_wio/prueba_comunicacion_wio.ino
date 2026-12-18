// muestra en pantalla lo que llega de la xiao y le manda paquetes de vuelta
// si Bytes sube jala el cable D6 -> pin 10, del otro lado se ve en el monitor de la xiao
#include <TFT_eSPI.h>
TFT_eSPI tft;
unsigned long t=0,tEnv=0;
long bytes=0;
int paso=0,g=-1;

void setup(){
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(3);
  Serial1.begin(115200);
}

void loop(){
  while(Serial1.available()){
    int b=Serial1.read();
    bytes++;
    if(b==255){
      paso=1;
    }
    else if(paso==1){
      g=b;
      paso=2;
    }
    else if(paso>=2){
      paso++;
      if(paso>3){
        paso=0;
      }
    }
  }

  // le manda algo a la xiao para probar pin 8 -> D7
  if(millis()-tEnv>=50){
    tEnv=millis();
    uint8_t p[5]={255,0,0,120,80};
    Serial1.write(p,5);
  }

  if(millis()-t>=300){
    t=millis();
    tft.setTextColor(TFT_WHITE,TFT_BLACK);
    tft.setCursor(10,60);
    tft.print("Bytes: ");
    tft.print(bytes);
    tft.print("      ");
    tft.setCursor(10,120);
    tft.print("Gesto: ");
    if(g==0){
      tft.print("PAPEL   ");
    }
    else if(g==1){
      tft.print("PIEDRA  ");
    }
    else if(g==2){
      tft.print("TIJERA  ");
    }
    else if(g==200){
      tft.print("nada    ");
    }
    else{
      tft.print("-       ");
    }
  }
}
