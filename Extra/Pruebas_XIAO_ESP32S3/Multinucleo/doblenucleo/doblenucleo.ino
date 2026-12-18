// codigo pedido a claude code
#include <Seeed_Arduino_SSCMA.h>

SSCMA IA;
TaskHandle_t tareaIA;

// volatile porque el otro nucleo las puede cambiar en cualquier momento
volatile int ultimaX = -1;
volatile int ultimaY = -1;
volatile int ojosX = 0;
volatile int ojosY = 0;

// nucleo 0: lee la camara y calcula
void tareaInferencia(void *parameter) {
  while (true) {
    if (IA.invoke(1, true, false) == 0 && IA.boxes().size() > 0) {
      ojosX = map(IA.boxes()[0].x, 30, 210, -12, 12);
      ojosY = map(IA.boxes()[0].y, 30, 220, -8, 8);
      ultimaX = IA.boxes()[0].x;
      ultimaY = IA.boxes()[0].y;
    }
    vTaskDelay(1);// cede 1ms para que no reinicie el watchdog
  }
}

void setup() {
  Serial.begin(115200);
  IA.begin();

  xTaskCreatePinnedToCore(
    tareaInferencia,
    "IA",
    10000,
    NULL,
    1,
    &tareaIA,
    0
  );
}

// nucleo 1: solo imprime, sin delay
void loop() {
  Serial.print("X: ");
  Serial.print(ultimaX);
  Serial.print("     Y: ");
  Serial.print(ultimaY);
  Serial.println();
}