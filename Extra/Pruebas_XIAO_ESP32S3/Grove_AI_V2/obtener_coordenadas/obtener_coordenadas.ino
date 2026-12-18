#include <Seeed_Arduino_SSCMA.h>//lib groove  
#include <HardwareSerial.h>//serial entre xiao y groove
SSCMA IA;//crea el objeto ia

int resultado;
int gesto=-1;
int ultgesto=-1; 
int x;

void setup() {
  Serial.begin(115200);
  IA.begin();//iniciar modulo ia

}

void loop() {
  resultado=IA.invoke(1, false, false);//inferencia

    if(resultado==0 && IA.boxes().size()>0){//si detecta algo
      gesto=IA.boxes()[0].target;//obtener gesto

      if(gesto!=ultgesto){
        ultgesto=gesto;
        Serial.print("Gesto detectado: ");
        Serial.println("");

        //coordenadas
        Serial.print("X: "); 
        Serial.println(IA.boxes()[0].x);
        Serial.print("Y: "); 
        Serial.println(IA.boxes()[0].y);
        Serial.print("W: "); 
        Serial.println(IA.boxes()[0].w);
        Serial.print("H: "); 
        Serial.println(IA.boxes()[0].h);

        if(gesto==0){
          Serial.println("PAPEL");
        }
        else if(gesto==1){
          Serial.println("PIEDRA");
        }
        else if(gesto==2){
          Serial.println("TIJERA");
        }
      }
    }  
  }
