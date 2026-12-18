// los 4 servos en su posicion de armado: cuello al centro y antenas verticales
// el cuello va con 410-2048 y las antenas con 500-2500 porque asi se montaron
#include <s3servo.h>

s3servo cuelloAbajo,cuelloArriba,antenaIzq,antenaDer;

void setup(){
  cuelloAbajo.attach(D1,0,0,180,410,2048);
  cuelloArriba.attach(D8,1,0,180,410,2048);
  antenaIzq.attach(D10,2,0,180,500,2500);
  antenaDer.attach(D9,3,0,180,500,2500);
  cuelloAbajo.write(90);
  cuelloArriba.write(90);
  antenaIzq.write(90);
  antenaDer.write(90);
}

void loop(){
}
