// sube y baja la cabeza lento, de +18 a -25 (grados de cabeza), antenas quietas
// la tabla sale del ensamble, los dos servos van en espejo
// writeDuty para no ir a saltos de 1 grado, asi se ve mas fluido
#include <s3servo.h>

float ARRIBA=18;// tope del diseño 20
float ABAJO=-25;// tope del diseño -30
const float PASO_G=0.1;
const int PASO_MS=16;
int SIGNO=-1;// con -1 ARRIBA si es arriba

s3servo cuello1,cuello2,antenaIzq,antenaDer;

// la libreria va en pasos de 1.22us, 410=500us y 2048=2500us
int aDuty(float g){
  return round(410+g*(2048-410)/180.0);
}

// cabeceo -> cuanto gira cada servo
const int N=10;
const float TABLA[N][3]={
  {-25,58.4,52.8},{-20,43.2,40.3},{-15,30.5,29.1},{-10,19.3,18.7},
  {-5,9.2,9.1},{0,0.0,0.0},{5,-8.6,-8.6},{10,-16.5,-16.7},
  {15,-23.9,-24.4},{18,-28.1,-28.8}
};

void servosPara(float cab,float &s1,float &s2){
  if(cab<=TABLA[0][0]){
    s1=TABLA[0][1];
    s2=TABLA[0][2];
    return;
  }
  for(int i=0;i<N-1;i++){
    if(cab<=TABLA[i+1][0]){
      float f=(cab-TABLA[i][0])/(TABLA[i+1][0]-TABLA[i][0]);
      s1=TABLA[i][1]+f*(TABLA[i+1][1]-TABLA[i][1]);
      s2=TABLA[i][2]+f*(TABLA[i+1][2]-TABLA[i][2]);
      return;
    }
  }
  s1=TABLA[N-1][1];
  s2=TABLA[N-1][2];
}

float cab=0,dir=1;
unsigned long t=0;

void setup(){
  Serial.begin(115200);
  cuello1.attach(D1,0,0,180,410,2048);// D1 el de abajo
  cuello2.attach(D8,1,0,180,410,2048);// D8 el de arriba
  antenaIzq.attach(D10,2,0,180,500,2500);
  antenaDer.attach(D9,3,0,180,500,2500);
  cuello1.write(90);
  cuello2.write(90);
  antenaIzq.write(90);
  antenaDer.write(90);
  delay(2000);// quieto un rato antes de empezar
}

void loop(){
  if(millis()-t>=PASO_MS){
    t=millis();
    cab=cab+dir*PASO_G;
    if(cab>=ARRIBA){
      cab=ARRIBA;
      dir=-1;
      Serial.println("ARRIBA");
    }
    if(cab<=ABAJO){
      cab=ABAJO;
      dir=1;
      Serial.println("ABAJO");
    }
    float s1,s2;
    servosPara(cab,s1,s2);
    cuello1.writeDuty(aDuty(90+SIGNO*s1));
    cuello2.writeDuty(aDuty(90-SIGNO*s2));// en espejo
  }
}
