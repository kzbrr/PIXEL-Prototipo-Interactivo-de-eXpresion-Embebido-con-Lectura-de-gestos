// para ver en el monitor si la camara si reconoce piedra papel o tijera
// sale el gesto, que tan seguro esta y donde esta la mano
#include <Seeed_Arduino_SSCMA.h>

SSCMA IA;
int ultimaX=-1;
int ultimaY=-1;
String gesto="nada";

void setup(){
  Serial.begin(115200);
  IA.begin();
}

void loop(){
  if(IA.invoke(1,true,false)==0&&IA.boxes().size()>0){
    ultimaX=IA.boxes()[0].x;
    ultimaY=IA.boxes()[0].y;

    // ids del modelo de sensecraft
    int g=IA.boxes()[0].target;
    if(g==0){
      gesto="PAPEL";
    }
    else if(g==1){
      gesto="PIEDRA";
    }
    else if(g==2){
      gesto="TIJERA";
    }
    else{
      gesto="?";
    }
    Serial.print(gesto);
    Serial.print("   confianza: ");
    Serial.print(IA.boxes()[0].score);
    Serial.print("%");
  }
  else{
    Serial.print("nada");
  }
  Serial.print("     X: ");
  Serial.print(ultimaX);
  Serial.print("     Y: ");
  Serial.println(ultimaY);
}
