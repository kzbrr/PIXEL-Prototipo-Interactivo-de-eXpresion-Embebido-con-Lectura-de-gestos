#include <s3servo.h>
s3servo motor;

void LaL(){ 
  // ir del centro hacia la derecha
  for(int i=90; i<=180; i++){
    motor.write(i);
    delay(5);
  }
  // regresar hacia la izquierda
  for(int i=180; i>=0; i--){
    motor.write(i);
    delay(5);
  }
  // volver al centro
  for(int i=0; i<=90; i++){
    motor.write(i);
    delay(5);
  }
}

void setup() {
  motor.attach(4);
  motor.write(90);
}

void loop() {
  LaL();
}
