#include <Seeed_Arduino_SSCMA.h>

SSCMA IA;
int ultimaX=-1;
int ultimaY=-1;
int ojosX=0;
int ojosY=0;

void setup() {
  Serial.begin(115200);
  IA.begin();
}

void loop() {
  if (IA.invoke(1, true, false)==0 && IA.boxes().size()>0) {
    ojosX=map(IA.boxes()[0].x, 30, 210, -12, 12);
    ojosY=map(IA.boxes()[0].y, 30, 220,-8, 8);
    ultimaX=IA.boxes()[0].x;
    ultimaY=IA.boxes()[0].y;
  }
  Serial.print("X: ");
  Serial.print(ultimaX);
  Serial.print("     Y: ");
  Serial.print(ultimaY);
  Serial.println();
}