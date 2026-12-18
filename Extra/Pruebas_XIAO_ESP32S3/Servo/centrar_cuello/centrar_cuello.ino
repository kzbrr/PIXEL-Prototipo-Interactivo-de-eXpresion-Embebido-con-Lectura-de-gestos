// deja los dos MG996R en el centro de verdad para armar los brazos y varillas
// 410-2048 en esta libreria son 500-2500us, asi 90 = 1500us
#include <s3servo.h>

s3servo cuelloAbajo,cuelloArriba;

void setup(){
  cuelloAbajo.attach(D1,0,0,180,410,2048);
  cuelloArriba.attach(D8,1,0,180,410,2048);
  cuelloAbajo.write(90);
  cuelloArriba.write(90);
}

void loop(){
}
