// prueba de los dos cables con la wio y de la camara
// el monitor dice que gesto ve y cuantos bytes llegan de la wio (D7)
// a la wio le manda el gesto por D6, cargar junto con prueba_comunicacion_wio
#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;
unsigned long t=0;
long recibidos=0;

void setup(){
  Serial.begin(115200);
  Serial1.begin(115200,SERIAL_8N1,44,43);// RX D7, TX D6
  IA.begin();
}

void loop(){
  int g=200,x=0,y=0;// 200 = no hay mano
  if(IA.invoke(1,true,false)==0&&IA.boxes().size()>0){
    g=IA.boxes()[0].target;
    x=IA.boxes()[0].x;
    y=IA.boxes()[0].y;
  }
  uint8_t p[4]={255,(uint8_t)constrain(g,0,254),(uint8_t)constrain(x,0,254),(uint8_t)constrain(y,0,254)};
  Serial1.write(p,4);

  while(Serial1.available()){
    Serial1.read();
    recibidos++;
  }

  if(millis()-t>500){
    t=millis();
    Serial.print("camara: ");
    if(g==0){
      Serial.print("PAPEL");
    }
    else if(g==1){
      Serial.print("PIEDRA");
    }
    else if(g==2){
      Serial.print("TIJERA");
    }
    else{
      Serial.print("nada");
    }
    Serial.print("   |   bytes de la wio: ");
    Serial.println(recibidos);
  }
}
