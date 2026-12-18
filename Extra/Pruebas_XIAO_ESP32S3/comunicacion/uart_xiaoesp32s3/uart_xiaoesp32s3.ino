//Codigo pedido a CLaude Code
#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;

void setup() {
  Serial.begin(115200);
  // Abre el puerto UART hacia la Wio.
  // Parámetros: velocidad, formato, pin RX (44 = D7), pin TX (43 = D6)
  Serial1.begin(115200, SERIAL_8N1, 44, 43);
  IA.begin();
}

void loop() {
  // Si la cámara detectó algo...
  if (IA.invoke(1, true, false)==0 && IA.boxes().size()>0) {
    // Convierte las coordenadas a bytes, con tope de 254 para no confundirlas con la marca
    uint8_t x=constrain(IA.boxes()[0].x, 0, 254);
    uint8_t y=constrain(IA.boxes()[0].y, 0, 254);

    // Manda el paquete: marca de inicio + x + y
    Serial1.write(255);
    Serial1.write(x);
    Serial1.write(y);
  }
}