// mueve las antenas poquito alrededor de vertical, las dos juntas
// izq en D10, der en D9
#include <s3servo.h>

s3servo antenaIzq,antenaDer;

const int CENTRO=90;// vertical
const int AMP=15;// de 75 a 105
const int PASO_MS=40;// mas grande mas lento
const bool INV_DER=true;// la der va en espejo, si se mueven contrarias poner false

int ang=CENTRO,dir=1;
unsigned long t=0;

void moverAntenas(int a){
  antenaIzq.write(a);
  antenaDer.write(INV_DER?180-a:a);
}

void setup(){
  Serial.begin(115200);
  antenaIzq.attach(D10,2,0,180,500,2500);
  antenaDer.attach(D9,3,0,180,500,2500);
  moverAntenas(CENTRO);
}

void loop(){
  if(millis()-t>=PASO_MS){
    t=millis();
    ang=ang+dir;
    if(ang>=CENTRO+AMP||ang<=CENTRO-AMP){
      dir=-dir;
    }
    moverAntenas(ang);
    Serial.println(ang);
  }
}
