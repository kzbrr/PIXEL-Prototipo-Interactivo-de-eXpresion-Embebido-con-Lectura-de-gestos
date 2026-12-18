#include <Servo.h>
/* el primer potenciometro controla el angulo de los servos
el segundo controla el multiplicador del servo 1
el tercero controla el multiplicador del servo 2
*/

/*tambien se pueden mapear los servos para que se muevan
igual (para subir y bajar la cabeza en vez
de inclinarla) pero no lo inclui en el codigo
*/

Servo servo1;
Servo servo2;

int angulo1=0;
int angulo2=0;

byte pot=A0;
byte fac1=A1;
byte fac2=A2;

int lectura;
int lecturav1;
int lecturav2;

float v1=1;//Son variaciones, por si en algun momento quisieramos
float v2=1;//que un servo no se mueva inversamente proporcional 


void mov(){ /*Mapea los servos inversamente, pero con v1 y v2
puedes modificar el movimiento de cu*/
  	
  lectura=analogRead(pot);
	angulo1=map(lectura, 0, 1023, 0, 180)*v1;	
	angulo2=map(lectura, 0, 1023, 180, 0)*v2;
  	/*Serial.print("Angulo 1 = ");
	Serial.println(angulo1);
  	Serial.print("Angulo 2 = ");
  	Serial.println(angulo2);*/
	servo1.write(angulo1);
    servo2.write(angulo2);
}

void mod1(){
	lecturav1=analogRead(fac1);
	v1=lecturav1/1023.0;
}
  /*cada servo controla el modificador de multiplicacion
  por si se quieren mover con proporcion distinta
  */

void mod2(){
	lecturav2=analogRead(fac2);
	v2=lecturav2/1023.0;  
}

void setup()
{
  	Serial.begin(9600);
	  servo1.attach(6);
	  servo2.attach(3);
  	pinMode(pot, INPUT);
  	pinMode(fac1, INPUT);
  	pinMode(fac2, INPUT);
}

void loop()
{

  
	mov();
  	mod1();
  	mod2();
}