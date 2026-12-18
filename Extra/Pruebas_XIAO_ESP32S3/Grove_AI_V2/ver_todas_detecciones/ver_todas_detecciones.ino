// imprime todo lo que detecta en cada lectura, no solo el primero
// sirve para ver con que confianza salen las falsas
#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;

void setup(){
  Serial.begin(115200);
  IA.begin();
}

void loop(){
  if(IA.invoke(1,true,false)!=0){
    Serial.println("error al leer la camara");
    return;
  }
  int n=IA.boxes().size();
  if(n==0){
    Serial.println("nada");
    return;
  }
  for(int i=0;i<n;i++){
    int g=IA.boxes()[i].target;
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
      Serial.print("?");
    }
    Serial.print(" ");
    Serial.print(IA.boxes()[i].score);
    Serial.print("%   ");
  }
  Serial.println();
}
