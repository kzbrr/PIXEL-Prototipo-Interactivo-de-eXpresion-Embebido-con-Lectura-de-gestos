// mide cuanto tarda cada lectura de la camara y que gesto ve
#include <Wire.h>
#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;
const char* NOM[]={"PAPEL","PIEDRA","TIJERA"};

void setup(){
  Serial.begin(115200);
  IA.begin();
  Wire.setClock(400000);
}

void loop(){
  unsigned long t=millis();
  int r=IA.invoke(1,true,false);
  unsigned long ms=millis()-t;
  if(r!=0){
    Serial.printf("ERROR %d  %lu ms\n", r, ms);
  } else if(IA.boxes().size()==0){
    Serial.printf("nada  %lu ms\n", ms);
  } else {
    int g=IA.boxes()[0].target;
    Serial.printf("%s  (%d%%)  %lu ms\n", g<3?NOM[g]:"?", IA.boxes()[0].score, ms);
  }
}