/*

╔═════════════════════════════════════════════════════════════════════╗
║                                                                     ║
║               ██████╗  ██╗ ██╗  ██╗ ███████╗ ██╗                    ║
║               ██╔══██╗ ██║ ╚██╗██╔╝ ██╔════╝ ██║                    ║
║               ██████╔╝ ██║  ╚███╔╝  █████╗   ██║                    ║
║               ██╔═══╝  ██║  ██╔██╗  ██╔══╝   ██║                    ║
║               ██║      ██║ ██╔╝ ██╗ ███████╗ ███████╗               ║
║               ╚═╝      ╚═╝ ╚═╝  ╚═╝ ╚══════╝ ╚══════╝               ║
║                                                                     ║
║  Prototipo Interactivo de eXpresion Embebido con Lectura de gestos  ║
║                             Versión 1.0                             ║
╚═════════════════════════════════════════════════════════════════════╝
           
La XIAO manda a la Wio Terminal por serial paquetes de 4 bytes:
[255],[gesto],[x],[y]

MODOS DE PIXEL QUE MUESTRA LA WIO:
+---------------+---------+-------------------+------------------------------------------+
| MODO          | COLOR   | GESTO             | COMPORTAMIENTO                           |
+---------------+---------+-------------------+------------------------------------------+
| PX-01 LIBRE   | cian    | sin mano o tijera | mira a lugares al azar y de vez en       |
|               |         |                   | cuando hace una expresión                |
+---------------+---------+-------------------+------------------------------------------+
| PX-02 CASTIGO | rojo    | papel             | cara triste con los ojos cerrados, se    |
|               |         |                   | agacha y echa las antenas atrás          |
+---------------+---------+-------------------+------------------------------------------+
| PX-03 TRACKEO | verde   | piedra            | sigue la mano (lo voy a mejorar, falla   |
|               |         |                   | con poca luz y por el rango de mov)      |
+---------------+---------+-------------------+------------------------------------------+
| PX-04 JUGANDO | magenta | joystick          | piedra, papel o tijera contra quien esté |
|               |         |                   | enfrente; la cara se hace chiquita para  |
|               |         |                   | que se vea el texto                      |
+---------------+---------+-------------------+------------------------------------------+
TODO: mejorar el trackeo, falla con poca luz y por el rango de los servos.

CONTROLES:
- Boton superior derecho: mutear sonidos.
- Boton central: lanza una expresion, sirve para probarlas.


CABLEADO:
- D6 de la XIAO -> Pin 10 (RXD) de la Wio Terminal.
- Pin 8 (TXD) de la Wio Terminal -> D7 de la XIAO.
- GND comun entre las dos placas.

*/ 

#include "cara_dibujo.h"
#include "cara_letras.h"
#include "cara_sonidos.h"
#include "cara_expresiones.h"

// ids del modelo de sensecraft
const int GESTO_PAPEL=0;
const int GESTO_PIEDRA=1;
const int GESTO_TIJERA=2;

// parametro para que con 2 paquetes seguidos iguales acepte gesto, si no una mala lectura cambia el modo
const int CONFIRMACIONES=2;

// rango de la camara, si los ojos se van al lado contrario cambiar INVERTIR_X/Y
const int CAM_X_MIN=30;
const int CAM_X_MAX=210;
const int CAM_Y_MIN=30;
const int CAM_Y_MAX=220;
const bool INVERTIR_X=true;
const bool INVERTIR_Y=false;

// modo juego con el joystick: true=encendido, false=apagado
const bool MODO_JUEGO=true;

// si no llega nada en este tiempo ya no hay mano
const unsigned long T_SIN_DATOS=1500;

// tiempos del modo libre en ms (random entre min y max)
const unsigned long EXPR_MIN=15000;
const unsigned long EXPR_MAX=23000;
const unsigned long MIR_MIN=1000;
const unsigned long MIR_MAX=2500;
const int PROB_PARPADEO=3;// 1 de cada 3

// cuanto se mueven los ojos desde el centro (en pixeles): 12 a los lados y 8 arriba/abajo
const float PX_MIR_X=1.1f;
const float PX_MIR_Y=0.75f;
const float SUAVE_LIBRE=0.18f;// seg, como medio seg en voltear
const float SUAVE_CAMARA=0.08f;

enum Estado{LIBRE,CASTIGO,TRACKEO,JUGANDO};
Estado edo=LIBRE;

float mirX=0,mirY=0;
float vX=0,vY=0;
float objX=0,objY=0;
unsigned long tMir=0,tExpr=0;
int ultRut=-1;

// datos del xiao
int gRx=-1;
int gesto=-1;// -1 es nada
int gAnt=-1;
int gCand=-1;
int cuenta=0;
int camX=0,camY=0;
unsigned long tPaq=0;
int edoRx=0;
int gTemp=0,xTemp=0;

// acepta un gesto hasta recibir CONFIRMACIONES paquetes iguales seguidos,
// asi una lectura suelta no cambia el modo
void actGesto(){
  if(gRx==gCand){
    if(cuenta<1000){
      cuenta++;
    }
  }
  else{
    gCand=gRx;
    cuenta=1;
  }
  if(cuenta>=CONFIRMACIONES){
    gesto=gCand;
  }
}

// 255 marca que inicia un nuevo paquete para que la wio no se confunda
void leerXiao(){
  while(Serial1.available()>0){
    int b=Serial1.read();
    if(b==255){
      edoRx=1;
    }
    else if(edoRx==1){
      gTemp=b;
      edoRx=2;
    }
    else if(edoRx==2){
      xTemp=b;
      edoRx=3;
    }
    else if(edoRx==3){
      gRx=gTemp;
      camX=xTemp;
      camY=b;
      edoRx=0;
      tPaq=millis();
      actGesto();
    }
  }
}

/* se llama entre franja y franja mientras se dibuja un cuadro. dibujar tarda,
y si no se lee la xiao aqui se llena el serial y los gestos llegan tarde.
el sonido solo se actualiza aqui en el juego, en los otros modos se oia raro */
void mientrasDibuja(){
  leerXiao();
  if(jugando&&millis()-tSnd>=16){
    actSonido();
  }
}

/* lleva un valor a su objetivo como resorte sin rebote: arranca suave, frena al
llegar y no se pasa. es el smoothdamp de unity, el polinomio de frena aproxima e^-x.
vel se guarda entre llamadas (por eso va por referencia), suave es mas o menos
cuanto tarda en llegar en segundos y dt va en segundos para no depender de los fps
(implementacion de claude) */
float acercar(float act,float obj,float &vel,float suave,float dt){
  float w=2/suave;
  float x=w*dt;
  float frena=1/(1+x+0.48f*x*x+0.235f*x*x*x);
  float dif=act-obj;
  float tmp=(vel+w*dif)*dt;
  vel=(vel-w*tmp)*frena;
  float nuevo=obj+(dif+tmp)*frena;

/* el suavizado nunca llega exacto, solo se acerca, cuando ya casi esta quieto se deja en el objetivo,
si no sigue cambiando en decimales y la pantalla se redibuja por nada*/
  if(fabsf(nuevo-obj)<0.01f&&fabsf(vel)<0.05f){
    vel=0;
    return obj;
  }
  return nuevo;
}

// Desplazamientos en pixeles desde el centro, en Y se usa un rango menor porque si las cejas suben demasiado chocan con el marco.
void nuevaMir(unsigned long ahora){
  switch(random(0,5)){
    case 0:
      objX=-12;
      objY=0;
      break;
    case 1:
      objX=12;
      objY=0;
      break;
    case 2:
      objX=0;
      objY=-8;
      break;
    case 3:
      objX=0;
      objY=8;
      break;
    default:
      objX=0;
      objY=0;
      break;
  }
  tMir=ahora+random(MIR_MIN,MIR_MAX);
}

// convierte la x,y de la camara al rango de los ojos (-12 a 12 y -8 a 8)
void seguirMano(){
  float fx=(float)(camX-CAM_X_MIN)/(CAM_X_MAX-CAM_X_MIN);
  float fy=(float)(camY-CAM_Y_MIN)/(CAM_Y_MAX-CAM_Y_MIN);
  fx=constrain(fx,0.0f,1.0f);
  fy=constrain(fy,0.0f,1.0f);
  if(INVERTIR_X){
    fx=1.0f-fx;
  }
  if(INVERTIR_Y){
    fy=1.0f-fy;
  }
  objX=-12.0f+fx*24.0f;
  objY=-8.0f+fy*16.0f;
}

void progExpr(unsigned long ahora){
  tExpr=ahora+random(EXPR_MIN,EXPR_MAX+1);
}

// que no repita la misma 2 veces
void hacerExpr(unsigned long ahora){
  int r=random(0,N_RUTINAS);
  if(r==ultRut){
    r=(r+1+random(0,N_RUTINAS-1))%N_RUTINAS;
  }
  ultRut=r;
  iniRut(r);
  objX=objY=0;// de frente se ve mejor
  progExpr(ahora+RUTINAS[r].dur);
}

void empezarJuego(unsigned long ahora);// esta mas abajo, en el modo juego

void cambiarEdo(Estado nuevo,unsigned long ahora){
  Estado viejo=edo;
  edo=nuevo;
  cancRut();

  // jugando cambia el tamaño, se hace de golpe porque animarlo era redibujar todo cada cuadro
  if(nuevo==JUGANDO||viejo==JUGANDO){
    jugando=(nuevo==JUGANDO);
    nZonas=0;// los colores del juego se quitan al entrar o salir
    cargarFondo(jugando);
    todoSucio=true;
  }
  switch(nuevo){
    case CASTIGO:
      cBase=&CARA_CASTIGO;
      objX=objY=0;
      break;
    case TRACKEO:
      cBase=&CARA_TRACKEO;
      break;
    default:
      cBase=&CARA_LIBRE;
      nuevaMir(ahora);
      progExpr(ahora);
      break;
  }
  if(nuevo==JUGANDO||viejo==JUGANDO){
    caraYa(*cBase);
    SONAR(S_HOLA);
  }
  if(nuevo==JUGANDO){
    empezarJuego(ahora);
  }
  else{
    pedir(*cBase);
  }
}


// modo juego: piedra, papel o tijera contra PIXEL
// sale del programa viejo de piedra_papel_tijera (cuenta, YA, resultado y menu)
// pero ahora todo lo decide la wio, el xiao nomas manda el gesto como siempre
// la cara chiquita va abajo a la der y el juego en lo que queda libre
// fases: 0 explicacion (solo al entrar), 1 cuenta, 2 resultado, 3 menu, 4 no vi la mano

const unsigned long T_LETRA=60;// ms por letra mientras habla, antes 90 y no daba tiempo de leer
const unsigned long T_LEER=3500;// cuanto se queda completa antes de contar
const unsigned long T_CUENTA=3000;// 3, 2, 1 y en el 3000 se toma el gesto
const unsigned long T_ESPERA_MANO=1200;// si en el YA no hay mano espera tantito
const unsigned long T_RESULTADO=2500;// cuanto se ve el resultado antes del menu
const unsigned long T_SIN_MANO=1500;// cuanto se ve el "no vi tu mano"
const unsigned long T_ELEGIR=2000;// mano encima del boton para elegirlo

// las letras no tienen acentos ni signos de apertura, por eso va asi
const char *EXPLICACION="Contare hasta tres, despues de eso elige piedra, papel o tijera y veamos quien gana!!";
const int LETRAS_X_RENGLON=24;

// botones del menu centrados arriba (abajo a la der esta la cara)
const int BOT_W=76,BOT_H=36,BOT_SEP=14,BOT_Y=88;
const int BOT_X1=160-BOT_W-BOT_SEP/2;// JUGAR
const int BOT_X2=160+BOT_SEP/2;// SALIR
const int CURSOR_Y=BOT_Y+BOT_H/2;// el circulito a la altura del centro de los botones

int fase=0;
unsigned long tFase=0;
int gestor=-1,rival=0,ganar=0;// ganar: 1 ganaste, 0 perdiste, 2 empate (como el viejo)
int puntosTu=0,puntosPx=0;
bool uiSucia=true;// hay que redibujar todo el juego
int ultSeg=-1;// para no redibujar el numero en cada vuelta
int ultLetras=-1;// letras de la explicacion ya dibujadas
int ultCursor=-100;
int botonSobre=-1;// 0 jugar, 1 salir, -1 ninguno
unsigned long tSobre=0;
unsigned long tBoca=0;
int pasoHabla=0;

String nombreg(int g){
  switch(g){
    case GESTO_PAPEL:
      return "PAPEL";
    case GESTO_PIEDRA:
      return "PIEDRA";
    case GESTO_TIJERA:
      return "TIJERA";
    default:
      return "?";
  }
}

// dibujo del juego
// todo va en el fondo (I) con las letras de cara_letras.h, asi sale igual que el letrero de arriba
// y luego se marca el rectangulo para mandarlo a la pantalla
// lo libre: franja de arriba (y 38-129) y abajo a la izq (x 0-171, y 130-239)
const float NIV_TEXTO=0.82;// mismo brillo que el letrero
const float NIV_FUERTE=0.95;// lo importante, casi blanco

// borra un pedazo del fondo y lo marca para mandarlo
void limpiar(int x0,int y0,int x1,int y1){
  x0=max(0,x0);
  y0=max(0,y0);
  x1=min(ANCHO-1,x1);
  y1=min(ALTO-1,y1);
  quitarZonas(x0,y0,x1,y1);// lo borrado ya no lleva color
  for(int y=y0;y<=y1;y++){
    memset(&I[y][x0],0,x1-x0+1);
  }
  marcarFondo(x0,y0,x1,y1);
}

void borrarJuego(){
  limpiar(0,38,ANCHO-1,129);// franja de arriba
  limpiar(0,130,171,ALTO-1);// esquina de abajo a la izquierda
}

// texto centrado en (cx,cy), s es el tamaño (la letra mide 6*s)
// pal: COLOR_BLANCO, COLOR_VERDE... o nullptr para dejar el color del modo
void texto(const String &t,float cx,float cy,float s,float nivel,const uint16_t *pal=nullptr){
  int n=t.length();
  float w=anchoTexto(t.c_str(),n,s);
  float x=cx-w/2,y=cy-3*s;
  if(pal!=nullptr){
    ponerZona((int)(x-6),(int)(y-6),(int)(x+w+6),(int)(y+6*s+6),pal);
  }
  for(int k=0;k<n;k++){
    letra(t[k],x+k*AVANCE*s,y,s,nivel);
  }
  marcarFondo((int)(x-8),(int)(y-8),(int)(x+w+8),(int)(y+6*s+8));
}

void marcador(){
  texto("TU "+String(puntosTu)+" - "+String(puntosPx)+" PIXEL",160,52,2.2,NIV_TEXTO,COLOR_BLANCO);
}

void cambiarFase(int f,unsigned long ahora){
  fase=f;
  tFase=ahora;
  uiSucia=true;
  ultSeg=-1;
  ultLetras=-1;
  ultCursor=-100;
  botonSobre=-1;
}

// al entrar explica una vez, las revanchas ya van directo a la cuenta
void empezarJuego(unsigned long ahora){
  puntosTu=0;
  puntosPx=0;
  tBoca=0;
  pasoHabla=0;
  cambiarFase(0,ahora);
}

// mientras escribe "habla" como en la prueba de las caras nuevas
// ojos felices y la boca cambiando, cada cambio suena "bla"
const Boca BOCAS_HABLA[6]={BOCA_SONRISA,BOCA_PUNTO,BOCA_D,BOCA_SONRISA_GRANDE,BOCA_PUNTO,BOCA_D};
// mas rapido que en la prueba (60/90, igual que las letras) para que la boca vaya con el texto
const unsigned long T_HABLA[6]={107,113,220,113,220,113};
void hablar(unsigned long ahora){
  if(tBoca==0||ahora-tBoca>=T_HABLA[pasoHabla]){
    if(tBoca!=0){
      pasoHabla=(pasoHabla+1)%6;
    }
    tBoca=ahora;
    Cuadro c={OJO_FELIZ,BOCAS_HABLA[pasoHabla],false,0};
    pedir(c);
  }
}

// si pierde se pone triste, si gana se rie, si empatan platica
void reaccionar(){
  if(ganar==1){
    pedir(CARA_CASTIGO);// perdio PIXEL
  }
  else if(ganar==0){
    iniRut(5);// R_RISA, gano PIXEL
  }
  else{
    iniRut(0);// R_HABLA, empate
  }
}

void jugarRonda(unsigned long ahora){
  gestor=gesto;
  rival=random(0,3);// papel=0, piedra=1, tijera=2
  if((gestor==GESTO_PAPEL&&rival==GESTO_PIEDRA)||(gestor==GESTO_PIEDRA&&rival==GESTO_TIJERA)||(gestor==GESTO_TIJERA&&rival==GESTO_PAPEL)){
    ganar=1;
    puntosTu++;
  }
  else if(gestor==rival){
    ganar=2;
  }
  else{
    ganar=0;
    puntosPx++;
  }
  reaccionar();
  cambiarFase(2,ahora);
}

// el circulito sigue la x de la mano (en espejo) sobre los dos botones
int cursorMano(){
  if(gesto==-1){
    return -100;
  }
  return constrain(map(camX,CAM_X_MIN,CAM_X_MAX,BOT_X2+BOT_W,BOT_X1),BOT_X1,BOT_X2+BOT_W);
}

// logica del juego, va en cada vuelta cuando edo==JUGANDO
void actJuego(unsigned long ahora){
  unsigned long t=ahora-tFase;

  if(fase==0){
    unsigned long escribir=strlen(EXPLICACION)*T_LETRA;
    if(t<escribir){
      hablar(ahora);
    }
    else if(t<escribir+T_LEER){
      pedir(*cBase);// termino de hablar
    }
    else{
      cambiarFase(1,ahora);
    }
  }
  else if(fase==1){
    // a los 3s se toma el gesto, si no hay mano espera tantito
    if(t>=T_CUENTA&&gesto!=-1){
      jugarRonda(ahora);
    }
    else if(t>=T_CUENTA+T_ESPERA_MANO){
      cambiarFase(4,ahora);
    }
  }
  else if(fase==2){
    if(t>=T_RESULTADO){
      if(!enRut()){
        pedir(*cBase);// si estaba triste regresa a la normal
      }
      cambiarFase(3,ahora);
    }
  }
  else if(fase==3){
    // menu: la mano mueve el cursor y 2s encima de un boton lo elige (como el viejo)
    int cursor=cursorMano();
    int sobre=-1;
    if(cursor>=0){
      sobre=(cursor<160)?0:1;// mitad izq JUGAR, mitad der SALIR
    }
    if(sobre!=botonSobre){
      botonSobre=sobre;
      tSobre=ahora;
    }
    if(sobre!=-1&&ahora-tSobre>=T_ELEGIR){
      if(sobre==0){
        cambiarFase(1,ahora);// revancha, ya no explica
      }
      else{
        cambiarEdo(LIBRE,ahora);// salir del juego
      }
    }
  }
  else if(fase==4){
    if(t>=T_SIN_MANO){
      cambiarFase(1,ahora);
    }
  }
}

// boton con marco, se va llenando mientras dejas la mano encima
// pal: verde para JUGAR, rojo para SALIR
void dibBoton(int x,const char *t,float avance,const uint16_t *pal){
  float cx=x+BOT_W/2.0f,cy=BOT_Y+BOT_H/2.0f;
  ponerZona(x-6,BOT_Y-6,x+BOT_W+6,BOT_Y+BOT_H+6,pal);
  marcoCaja(cx,cy,BOT_W/2.0f,BOT_H/2.0f,6,2.0f,NIV_TEXTO);
  float w=(BOT_W-8)*avance;
  if(w>1){
    caja(x+4+w/2,cy,w/2,BOT_H/2.0f-4,3,0.35);// relleno tenue para que se lea el texto
  }
  texto(t,cx,cy,2.0,NIV_FUERTE);
}

// renglones de la explicacion, se cortan en los espacios una sola vez
int renIni[6],renFin[6],nRen=0;
void partirExplicacion(){
  int n=strlen(EXPLICACION);
  int ini=0;
  nRen=0;
  while(ini<n&&nRen<6){
    int fin=min(n,ini+LETRAS_X_RENGLON);
    if(fin<n){
      int corte=fin;
      while(corte>ini&&EXPLICACION[corte]!=' '){
        corte--;
      }
      if(corte>ini){
        fin=corte;
      }
    }
    renIni[nRen]=ini;
    renFin[nRen]=fin;
    nRen++;
    ini=fin;
    while(ini<n&&EXPLICACION[ini]==' '){
      ini++;
    }
  }
}

// solo las letras nuevas (de desde a hasta), asi parece que se va escribiendo
const float S_EXPLICA=2.4;
void escribirExplicacion(int desde,int hasta){
  if(nRen==0){
    partirExplicacion();
  }
  for(int r=0;r<nRen;r++){
    float y=50+r*20-3*S_EXPLICA;
    for(int k=max(desde,renIni[r]);k<min(hasta,renFin[r]);k++){
      float x=14+(k-renIni[r])*AVANCE*S_EXPLICA;
      letra(EXPLICACION[k],x,y,S_EXPLICA,NIV_TEXTO);
      marcarFondo((int)x-8,(int)y-8,(int)(x+5*S_EXPLICA)+8,(int)(y+6*S_EXPLICA)+8);
    }
  }
}

// dibuja solo lo que cambio (todo si uiSucia), va antes de actPantalla para que salga en el mismo cuadro
void dibujarJuego(unsigned long ahora){
  unsigned long t=ahora-tFase;

  if(uiSucia){
    borrarJuego();
    if(fase!=0){
      marcador();
    }
  }

  if(fase==0){
    int letras=min((int)strlen(EXPLICACION),(int)(t/T_LETRA));
    if(uiSucia){
      ultLetras=0;
      ponerZona(0,38,ANCHO-1,129,COLOR_BLANCO);// la explicacion va en blanco
    }
    if(letras>ultLetras){
      escribirExplicacion(ultLetras,letras);
      ultLetras=letras;
    }
  }
  else if(fase==1){
    if(uiSucia){
      texto("PIEDRA, PAPEL O TIJERA",160,86,2.2,NIV_TEXTO);
    }
    int seg=3-(int)(t/1000);
    if(seg!=ultSeg||uiSucia){
      ultSeg=seg;
      limpiar(0,130,171,ALTO-1);
      if(seg>0){
        texto(String(seg),85,182,7,NIV_FUERTE);
      }
      else{
        texto("YA!",85,182,6,NIV_FUERTE);
      }
    }
  }
  else if(fase==2&&uiSucia){
    texto("TU: "+nombreg(gestor),160,84,2.2,NIV_TEXTO,COLOR_BLANCO);
    texto("PIXEL: "+nombreg(rival),160,110,2.2,NIV_TEXTO);
    if(ganar==1){
      texto("GANASTE",85,180,3.2,NIV_FUERTE);
    }
    else if(ganar==0){
      texto("PERDISTE",85,180,3.0,NIV_FUERTE);
    }
    else{
      texto("EMPATE",85,180,3.2,NIV_FUERTE);
    }
  }
  else if(fase==3){
    if(uiSucia){
      // abajo a la izq se queda lo de la ronda
      texto("TU: "+nombreg(gestor),85,150,2.0,NIV_TEXTO,COLOR_BLANCO);
      texto("PIXEL: "+nombreg(rival),85,174,2.0,NIV_TEXTO);
      texto("PON TU MANO EN",85,204,1.5,NIV_TEXTO,COLOR_BLANCO);
      texto("UN BOTON 2 S",85,219,1.5,NIV_TEXTO,COLOR_BLANCO);
    }
    // circulito de la mano encima de los botones
    // solo se redibuja si la mano se movio o el relleno avanzo, el brillo es pesado
    int cursor=cursorMano();
    float av=(botonSobre==-1)?0:min(1.0f,(ahora-tSobre)/(float)T_ELEGIR);
    int pasoAv=(int)(av*12);
    static int ultPasoAv=-1;
    if(abs(cursor-ultCursor)>3||pasoAv!=ultPasoAv||uiSucia){
      limpiar(BOT_X1-8,BOT_Y-6,BOT_X2+BOT_W+8,BOT_Y+BOT_H+5);
      dibBoton(BOT_X1,"JUGAR",botonSobre==0?av:0,COLOR_VERDE);
      dibBoton(BOT_X2,"SALIR",botonSobre==1?av:0,COLOR_ROJO);
      if(cursor>=0){
        elipse(cursor,CURSOR_Y,7,7,1.0);// lo mas brillante, se ve encima
      }
      ultCursor=cursor;
      ultPasoAv=pasoAv;
    }
  }
  else if(fase==4&&uiSucia){
    texto("NO VI",85,165,3.2,NIV_FUERTE);
    texto("TU MANO",85,197,3.2,NIV_FUERTE);
  }

  uiSucia=false;
}

// aviso al xiao
// le dice el modo y a donde miran los ojos para que mueva el cuello y las antenas (pin 8 -> D7)
// [255][modo][reaccion][ojoX][ojoY], lo de adentro nunca vale 255
//   modo igual que el enum: 0 libre, 1 castigo, 2 trackeo, 3 jugando
//   reaccion solo con el resultado del juego: 1 gano PIXEL, 2 perdio, 3 empate
//   ojoX 0-240 y ojoY 0-160 (120 y 80 el centro)
unsigned long tEnvio=0;
void enviarEstado(unsigned long ahora){
  if(ahora-tEnvio<50){
    return;
  }
  tEnvio=ahora;
  uint8_t reac=0;
  if(edo==JUGANDO&&fase==2){
    if(ganar==0){
      reac=1;// gano PIXEL
    }
    else if(ganar==1){
      reac=2;// perdio PIXEL
    }
    else{
      reac=3;// empate
    }
  }
  uint8_t p[5];
  p[0]=255;
  p[1]=(uint8_t)edo;
  p[2]=reac;
  p[3]=(uint8_t)constrain((int)roundf((objX+12)*10),0,240);
  p[4]=(uint8_t)constrain((int)roundf((objY+8)*10),0,160);
  Serial1.write(p,5);
}

unsigned long tAnt=0;
bool botonA=false,botonB=false,joystick=false;
unsigned long tJoy=0;

void setup(){
  randomSeed(micros()+analogRead(A0));
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setSwapBytes(false);// la paleta ya trae los bytes volteados
  pinMode(WIO_KEY_A,INPUT_PULLUP);
  pinMode(WIO_KEY_B,INPUT_PULLUP);
  pinMode(WIO_5S_PRESS,INPUT_PULLUP);
  pinMode(WIO_BUZZER,OUTPUT);
  Serial1.begin(115200);

  initColores();
  initColoresJuego();
  cargarFondo(false);
  unsigned long ahora=millis();
  avanzar(ahora);
  caraYa(CARA_LIBRE);
  nuevaMir(ahora);
  progExpr(ahora);
  tAnt=ahora;
  SONAR(S_HOLA);
}

void loop(){
  // primero leer y luego millis, al reves tPaq puede quedar despues de ahora y la resta da basura
  leerXiao();
  unsigned long ahora=millis();

  bool a=digitalRead(WIO_KEY_A)==LOW;
  if(a&&!botonA){
    SONIDO=!SONIDO;
  }
  botonA=a;

  // antirrebote del joystick
  bool j=digitalRead(WIO_5S_PRESS)==LOW;
  bool cambioJ=MODO_JUEGO&&j&&!joystick&&ahora-tJoy>250;// si MODO_JUEGO es false, el joystick no hace nada
  if(j!=joystick){
    tJoy=ahora;
  }
  joystick=j;

  if(gesto!=-1&&ahora-tPaq>=T_SIN_DATOS){
    gesto=-1;
    gCand=-1;
    cuenta=0;
  }

  // en jugando los gestos no cambian de modo, se usan para el juego
  Estado quiere;
  if(cambioJ){
    quiere=(edo==JUGANDO)?LIBRE:JUGANDO;
  }
  else if(edo==JUGANDO){
    quiere=JUGANDO;
  }
  else if(gesto==GESTO_PIEDRA){
    quiere=TRACKEO;
  }
  else if(gesto==GESTO_PAPEL){
    quiere=CASTIGO;
  }
  else{
    quiere=LIBRE;
  }
  avanzar(ahora);
  if(quiere!=edo){
    cambiarEdo(quiere,ahora);
  }

  // tijera: voltea luego luego para que se note que lo vio
  if(gesto!=gAnt){
    if(gesto==GESTO_TIJERA&&edo==LIBRE&&!enRut()){
      nuevaMir(ahora);
    }
    gAnt=gesto;
  }

  if(edo==LIBRE||edo==JUGANDO){
    bool b=digitalRead(WIO_KEY_B)==LOW;
    if(b&&!botonB&&!enRut()&&edo==LIBRE){
      hacerExpr(ahora);
    }
    botonB=b;
    if(!enRut()){
      // en el juego no hace expresiones al azar, solo reacciona al resultado
      if(edo==LIBRE&&(long)(ahora-tExpr)>=0){
        hacerExpr(ahora);
      }
      else if((long)(ahora-tMir)>=0){
        nuevaMir(ahora);
        if(random(0,PROB_PARPADEO)==0){
          parpadear();
        }
      }
    }
  }
  else if(edo==TRACKEO){
    seguirMano();
  }
  else{
    objX=objY=0;
  }

  float dt=(ahora-tAnt)/1000.0f;
  tAnt=ahora;
  float suave=(edo==TRACKEO)?SUAVE_CAMARA:SUAVE_LIBRE;
  mirX=acercar(mirX,objX,vX,suave,dt);
  mirY=acercar(mirY,objY,vY,suave,dt);
  despX=mirX*PX_MIR_X;
  despY=mirY*PX_MIR_Y;

  actSonido();

  // el color cambia cuando llega la cara nueva (ojos cerrados), asi no se nota
  int tb=tinte(act.ojos);
  if(tb!=palB||palMez!=1){
    armarPaleta(tb,tb,1);
    todoSucio=true;
  }

  if(edo==JUGANDO){
    actJuego(ahora);
  }

  enviarEstado(ahora);

  // el juego se dibuja en el fondo antes de mandar la pantalla para que salga en el mismo cuadro
  if(edo==JUGANDO){
    dibujarJuego(ahora);
  }

  armarCara();
  actPantalla();
}
