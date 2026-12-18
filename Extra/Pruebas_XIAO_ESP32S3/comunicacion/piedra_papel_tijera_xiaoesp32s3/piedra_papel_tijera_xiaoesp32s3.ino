#include <Seeed_Arduino_SSCMA.h>//lib groove
#include <HardwareSerial.h>//serial entre xiao y groove

HardwareSerial WioSerial(1);
SSCMA IA;//crea el objeto ia

TaskHandle_t tareaIA;
TaskHandle_t tareaJuego;

int ultgesto=-1, x, res, ganar, resultado, gesto=-1, estado=1, gestor, ultest=-1;//1 jugando, 2 esperando, 3 volver a jugar
bool inicio1;
unsigned long ultiempo=0, contador=0, tiempoactual, ultinf=0;
const int tiempoespera=50;

void tareaInferencia(void *parameter){
  while(true){
    if(millis()-ultinf>=5){
      ultinf=millis();
      resultado=IA.invoke(1,false,false);

      if(resultado==0 && IA.boxes().size()>0){
        gesto=IA.boxes()[0].target; 
        x=IA.boxes()[0].x+(IA.boxes()[0].w/2);
      }
    }
  }
}

void jugar(void *parameter){
  while(true){
    switch(estado){
      case 1:
        if(ultest!=estado){
          WioSerial.write((uint8_t)estado);
          ultest=estado;
        }
        if(inicio1==true){
          contador=millis();
          inicio1=false;
        }
        if(millis()-contador>=3000){
          gestor=gesto;
          inicio1=true;
          estado=2;
        }
        break;

      case 2:
        if(ultest!=estado){
          WioSerial.write((uint8_t)estado);
          ultest=estado;
        }
        res=random(0,3);//papel=0, piedra=1, tijera=2
        WioSerial.write((uint8_t)gestor);
        WioSerial.write((uint8_t)res);

        if((gestor==0 && res==1) || (gestor==1 && res==2) || (gestor==2 && res==0)){
          ganar=1;//ganar
        }
        else if (gestor == res){
          ganar=2;//empate
        }
        else{
          ganar=0;//perder
        }
        WioSerial.write((uint8_t)ganar);
        estado=3;
        break;

      case 3:
        if(ultest!=estado){
          WioSerial.write((uint8_t)estado);
          ultest=estado;
        }
        if(x>=170 && x<=240){
          if(inicio1==true){
            contador=millis();
            inicio1=false;
          }
          if(millis()-contador>=2000){
            estado=1;
            inicio1=true;
          }
        }
        else{
          inicio1=true;
        }
      break;
    }

    tiempoactual=millis();
    if(gesto!=ultgesto || tiempoactual-ultiempo>tiempoespera){
      ultgesto=gesto;
      ultiempo=tiempoactual;
      WioSerial.write(255);
      WioSerial.write((uint8_t)gesto);
      WioSerial.write((uint8_t)x);
    }
  }
}

void setup() {
  randomSeed(micros());
  Serial.begin(115200);
  IA.begin();
  inicio1=true;
  estado=1;
  WioSerial.begin(115200,SERIAL_8N1,44,43);// RX=D7, TX=D6

  xTaskCreatePinnedToCore(
    tareaInferencia,
    "IA",
    10000,
    NULL,
    1,
    &tareaIA,
    0
  );

  xTaskCreatePinnedToCore(
    jugar,
    "PIEDRA PAPEL O TIJERA",
    3000,
    NULL,
    1,
    &tareaJuego,
    1
  );
}

void loop() {
}