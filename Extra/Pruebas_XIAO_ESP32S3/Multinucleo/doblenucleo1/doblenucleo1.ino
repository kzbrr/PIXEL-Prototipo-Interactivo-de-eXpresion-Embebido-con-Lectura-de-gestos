//Codigo pedido a Claude Code
#include <Seeed_Arduino_SSCMA.h>

SSCMA IA;
TaskHandle_t tareaIA;

// volatile: otro núcleo puede cambiar estas variables en cualquier momento
volatile int ultimaX = -1;
volatile int ultimaY = -1;
volatile int ojosX = 0;
volatile int ojosY = 0;

// Núcleo 0: lee la cámara y calcula
void tareaInferencia(void *parameter) {
  while (true) {
    if (IA.invoke(1, true, false) == 0 && IA.boxes().size() > 0) {
      ojosX = map(IA.boxes()[0].x, 30, 210, -12, 12);
      ojosY = map(IA.boxes()[0].y, 30, 220, -8, 8);
      ultimaX = IA.boxes()[0].x;
      ultimaY = IA.boxes()[0].y;
    }
    vTaskDelay(1);// cede 1 ms al sistema para evitar el reinicio por watchdog
  }
}

void setup() {
  Serial.begin(115200);
  IA.begin();

  xTaskCreatePinnedToCore(
    tareaInferencia,// función que se ejecutará
    "IA",// nombre de la tarea
    10000,// memoria (stack)
    NULL,// parámetro
    1,// prioridad
    &tareaIA,// handle
    0// núcleo 0
  );
}

// Núcleo 1: solo imprime, sin delay
void loop() {
  Serial.print("X: ");
  Serial.print(ultimaX);
  Serial.print("     Y: ");
  Serial.print(ultimaY);
  Serial.println();
}