# Planificación de PIXEL

El objetivo cambió durante el proyecto. La idea inicial era una cabeza de dos ejes (servos MG995 con pan y tilt) que siguiera caras. Al final PIXEL usa dos MG996R con un mecanismo de varillas, el modelo de piedra, papel o tijera en vez del de caras, una cara animada en la Wio Terminal y antenas móviles con dos SG90. El plan original sigue en el historial del repositorio.

## Versión 1.0 (terminada, diciembre de 2026)

| Etapa | Qué se hizo | Estado |
|---|---|---|
| 1. Visión | Modelo de piedra, papel o tijera en la Grove Vision AI V2; lectura del gesto y la posición de la mano en el XIAO | Completada |
| 2. Servos | Pruebas con uno y dos servos; centrado y movimiento suave | Completada |
| 3. Dos núcleos | Cámara en el núcleo 0 y servos en el núcleo 1 del ESP32-S3 | Completada |
| 4. Comunicación | Paquetes con marca 255 en los dos sentidos entre el XIAO y la Wio | Completada |
| 5. Cara | Cuatro modos, expresiones, sonidos y el juego de piedra, papel o tijera | Completada |
| 6. Diseño mecánico | Rediseño en FreeCAD: cabeza, antenas, mecanismo de varillas y base | Completada |
| 7. Impresión y ensamble | Todas las piezas impresas y armadas | Completada |
| 8. Movimiento por modo | Cuello y antenas según el modo que manda la Wio | Completada |

## Siguiente versión

### Mecánica
- [ ] Quitar los hexágonos de los pernos y las tapitas del cuello.
- [ ] Rehacer la articulación de arriba (el perno y la tapita superior no ajustaron).
- [ ] Cambiar los pasadores impresos por agujeros pensados para tornillo.
- [ ] Imprimir las rótulas en PETG.

### Electrónica
- [ ] Cambiar la fuente de laboratorio por una fuente propia de 5 V (6 A o más) dentro de la base.
- [ ] Ordenar el cableado dentro de la base.

### Visión y software
- [ ] Medir el porcentaje de aciertos de cada gesto, con buena y con poca luz.
- [ ] Mejorar la detección de piedra, reentrenando el modelo o filtrando por confianza.
- [ ] Mejorar el trackeo (falla con poca luz y por el rango de los servos).

### Ideas para después
- [ ] Modelo de detección de caras para que PIXEL siga a las personas.
- [ ] Modelo propio en SenseCraft con más gestos.
- [ ] Más expresiones y juegos en la pantalla.
