# PIXEL

**Prototipo Interactivo de eXpresión Embebido con Lectura de gestos**

PIXEL es una cabeza robótica impresa en 3D que ve tu mano con una cámara, reconoce si haces piedra, papel o tijera, y reacciona: cambia de cara en su pantalla, mueve el cuello y mueve las antenas. También puedes jugar piedra, papel o tijera contra ella.

<p align="center">
  <img src="img/pixel_portada.jpg" width="360" alt="PIXEL terminada">
</p>

Versión 1.0, diciembre de 2026.

## Qué hace

Cada gesto pone a PIXEL en un modo distinto. La cara cambia de color y de expresión, y el cuello y las antenas se mueven según el modo.

<p align="center">
  <img src="img/pixel_modos.jpg" width="820" alt="Modos libre, trackeo y castigo">
</p>

| Gesto | Modo | Cara | Cuello y antenas |
|---|---|---|---|
| Sin mano o tijera | PX-01 Libre | Cian. Mira a varios lados, parpadea y de vez en cuando hace una expresión | Inclina la cabeza hacia donde miran los ojos; las antenas hacen tics |
| Papel | PX-02 Castigo | Roja, triste y con los ojos cerrados | Se agacha y echa las antenas hacia atrás |
| Piedra | PX-03 Trackeo | Verde, los ojos siguen la mano | Voltea hacia la mano cuando se acerca a la orilla de la imagen |
| Joystick | PX-04 Jugando | Magenta, con el juego de piedra, papel o tijera | Se queda quieta y reacciona al resultado |

## Cómo funciona

1. La cámara OV5647 manda la imagen a la Grove Vision AI V2, que corre el modelo de piedra, papel o tijera de SenseCraft.
2. El XIAO ESP32-S3 le pide el resultado por I²C (en su núcleo 0) y le manda a la Wio Terminal el gesto y la posición de la mano: `[255][gesto][x][y]`.
3. La Wio confirma el gesto, cambia de modo y dibuja la cara.
4. Cada 50 ms la Wio le regresa al XIAO el modo y hacia dónde miran los ojos: `[255][modo][reacción][ojoX][ojoY]`.
5. Con eso el XIAO mueve los cuatro servos en su núcleo 1, con arranques y frenados suaves.

## Hardware

| Componente | Para qué |
|---|---|
| Seeed XIAO ESP32-S3 | Lee la cámara y mueve los servos |
| Grove Vision AI V2 + cámara OV5647 | Detecta el gesto dentro del módulo, sin computadora ni internet |
| Wio Terminal | La cara de PIXEL, los modos y el juego |
| 2 servos MG996R | Cuello |
| 2 micro servos SG90 | Antenas |
| Fuente de 5 V (hasta 6 A) | Alimentación de los servos |

## Conexiones

<p align="center">
  <img src="img/conexiones.png" width="760" alt="Diagrama de conexiones">
</p>

- El XIAO y la Wio se alimentan cada uno con su cable USB-C.
- El positivo de los cuatro servos va a la fuente de 5 V, nunca al XIAO.
- Todas las tierras van juntas: fuente, servos, XIAO y Wio.
- Señales de los servos: D1 y D8 para el cuello, D10 y D9 para las antenas izquierda y derecha.
- UART: D6 (TX) del XIAO al pin 10 (RXD) de la Wio, y pin 8 (TXD) de la Wio al D7 (RX) del XIAO.

## Diseño mecánico

Todo se diseñó en FreeCAD. La cabeza va sobre un mecanismo de varillas: los dos MG996R se quedan abajo, en la base, y entre los dos hacen que la cabeza suba, baje y gire sobre un eje inclinado.

<p align="center">
  <img src="img/ensamble_vistas.png" width="760" alt="Ensamble en FreeCAD">
</p>

<p align="center">
  <img src="img/animacion_mecanismo.gif" width="760" alt="Simulación del mecanismo">
</p>

<p align="center">
  <img src="img/cabeza_explosionada.png" width="760" alt="Vista explosionada de la cabeza">
</p>

Las antenas van directo al estriado de dos SG90 que están dentro de la cabeza.

<p align="center">
  <img src="img/antenas.png" width="620" alt="Antenas a 0, 45 y 90 grados">
</p>

## Impresión

Las piezas se imprimieron en una Bambu Lab A1.

- Todo en PLA, menos la base (PETG) y las rótulas de las varillas, que conviene hacer en PETG porque las de PLA se rompieron.
- Secar el filamento antes de imprimir el cuello y el cuello superior.
- Los pasadores impresos pueden no sujetar bien; en el prototipo casi todo se armó con tornillos M3.

## Cómo cargarlo

1. Carga en la Grove Vision AI V2 el modelo de piedra, papel o tijera desde [SenseCraft AI](https://sensecraft.seeed.cc/ai/). Hazlo antes de montar el cuello, porque después su USB-C queda tapado.
2. Abre `PIXEL_XIAO.ino` en el IDE de Arduino y súbelo al XIAO ESP32-S3. Necesita las librerías `Seeed_Arduino_SSCMA` y `s3servo`.
3. Abre `PIXEL_WIO.ino` y súbelo a la Wio Terminal. Usa `TFT_eSPI`, que ya viene con el paquete de placas de la Wio. Los archivos `.h` van junto al `.ino`.
4. Antes de poner los brazos de los servos, corre la prueba `centrar_cuello` para dejarlos en el centro.
5. Conecta todo con la fuente apagada y enciéndela ya con los códigos cargados.

## Estado

La versión 1.0 funciona completa: reconoce los tres gestos, tiene los cuatro modos y el juego, y mueve el cuello y las antenas. Lo que sigue está en la planificación del proyecto.

La documentación completa, con el diseño, las pruebas, los problemas que salieron y cómo se resolvieron, está en el PDF de la documentación.
