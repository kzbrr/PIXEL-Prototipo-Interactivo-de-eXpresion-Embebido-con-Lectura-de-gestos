#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;
TaskHandle_t tareaIA;

volatile int ultimaX = -1;
volatile int ultimaY = -1;
volatile int ojosX = 0;
volatile int ojosY = 0;

// Núcleo 0: lee la cámara, calcula y envía a la Wio
void tareaInferencia(void *parameter) {
  while (true) {
    if (IA.invoke(1, true, false) == 0 && IA.boxes().size() > 0) {
      int x = IA.boxes()[0].x;
      int y = IA.boxes()[0].y;

      ultimaX = x;
      ultimaY = y;
      ojosX = constrain(map(x, 30, 210, -12, 12), -12, 12);// constrain evita salirse del rango
      ojosY = constrain(map(y, 30, 220, -8, 8), -8, 8);

      // Paquete: marca de inicio + x + y.
      // constrain(.., 0, 254) asegura que nunca se mande un 255 como dato.
      Serial1.write(255);
      Serial1.write((uint8_t)constrain(x, 0, 254));
      Serial1.write((uint8_t)constrain(y, 0, 254));
    }
    vTaskDelay(1);
  }
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, 44, 43);
  IA.begin();

  xTaskCreatePinnedToCore(tareaInferencia, "IA", 10000, NULL, 1, &tareaIA, 0);
}

void loop() {
}