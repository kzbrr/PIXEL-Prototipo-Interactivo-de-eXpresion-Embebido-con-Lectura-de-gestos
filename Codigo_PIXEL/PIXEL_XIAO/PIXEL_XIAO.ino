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

x, y se limitan a 0-254 para que nunca valgan 255 y la Wio sepa cuando empieza un paquete.

La Wio le regresa cada 50 ms paquetes de 5 bytes:
[255],[modo],[reaccion],[ojoX],[ojoY]
- modo: 0 libre, 1 castigo, 2 trackeo, 3 jugando
- reaccion (solo al ver el resultado del juego): 1 gano PIXEL, 2 perdio, 3 empate
- ojoX 0-240 y ojoY 0-160 (120 y 80 es el centro), a donde miran los ojos
Si la Wio no manda nada en 1 s, la cabeza regresa al centro despacio.

NUCLEOS:
- Nucleo 0: inferencia de la camara y envio del gesto.
- Nucleo 1 (loop): lee a la Wio y mueve los servos cada 15 ms, sin delay.

CÓMO FUNCIONAN LOS SERVOS EN CADA MODO:
+---------------+----------------------------------------+-----------------------------+
| MODO          | CUELLO                                 | ANTENAS                     |
+---------------+----------------------------------------+-----------------------------+
| PX-01 LIBRE   | se inclina hacia donde miran los ojos  | de vez en cuando se mueven  |
|               | y a veces se queda de frente           | juntas adelante o atras     |
+---------------+----------------------------------------+-----------------------------+
| PX-02 CASTIGO | se agacha                              | todo lo posible hacia atras |
+---------------+----------------------------------------+-----------------------------+
| PX-03 TRACKEO | voltea hacia la mano cuando se sale    | un poco hacia adelante      |
|               | del centro de la imagen                |                             |
+---------------+----------------------------------------+-----------------------------+
| PX-04 JUGANDO | quieta, reacciona al resultado y       | aletean si gana y van hacia |
|               | regresa                                | atras si pierde             |
+---------------+----------------------------------------+-----------------------------+

CABLEADO:
- D6 (TX) de la XIAO -> Pin 10 (RXD) de la Wio Terminal.
- Pin 8 (TXD) de la Wio Terminal -> D7 (RX) de la XIAO.
- D1: servo del cuello de abajo (MG996R, el de la base). D8: el de arriba.
- D10: antena izquierda (SG90). D9: antena derecha.
- Positivo de los servos a la fuente de 5 V, no a la XIAO.
- GND comun entre la XIAO, la Wio, la fuente y los servos.

*/

#include <Seeed_Arduino_SSCMA.h>
#include <s3servo.h>
SSCMA IA;

TaskHandle_t tareaIA;
int x, y, gesto;
volatile unsigned long tDet=0;// ultima vez que vio la mano

// en el nucleo 0 se lee y se envia el paquete de datos
void tareaInferencia(void *parameter){
  while (true){
    if (IA.invoke(1, true, false)==0 && IA.boxes().size()>0){
      gesto=IA.boxes()[0].target;
      x=IA.boxes()[0].x;
      y=IA.boxes()[0].y;
      tDet=millis();

      //se envia como arreglo porque al mandarlos individualmente se leian datos erroneos
      uint8_t paquete[4];
      paquete[0]=255;
      paquete[1]=constrain(IA.boxes()[0].target, 0, 254);
      paquete[2]=constrain(x, 0, 254);
      paquete[3]=constrain(y, 0, 254);
      Serial1.write(paquete, 4);
    }
    vTaskDelay(1);// pausa en cada vuelta para nque no se bloquee el nucleo 0
  }
}


// servos (se mueven en el nucleo 1)
// los dos MG996R del cuello y los dos SG90 de las antenas
s3servo cuelloAbajo,cuelloArriba,antenaIzq,antenaDer;

// ajustes del movimiento: angulos en grados, velocidades en grados/s y tiempos en ms

// sentido de cada movimiento, salieron probando. si algo va al reves se cambia a 1 o -1
const int SIGNO_CUELLO=-1;
const int SIGNO_GIRO=1;
const int SIGNO_ANTENAS=-1;
const int SIGNO_TRACK_X=-1;
const int SIGNO_TRACK_Y=-1;

// limites del mecanismo, salen del ensamble, no subirlos
const float CAB_MAX=15;// el diseño da 20, se dejamargen
const float CAB_MIN=-20;
const float GIRO_MAX=10;// con la cabeza muy agachada baja solo a 5
const float ANT_MAX=40;// desde vertical, mas ya no da el servo como quedo montado

// libre: la cabeza sigue un poco a los ojos y a ratos se queda de frente
const float CAB_LIBRE=8;
const float GIRO_LIBRE=8;
const float VEL_LIBRE=20;
const unsigned long CENTRO_MIN=12000,CENTRO_MAX=25000;// cada cuanto se pone de frente
const unsigned long CENTRO_DUR_MIN=3000,CENTRO_DUR_MAX=5000;
const float ANT_TIC=15;// tic de las antenas
const unsigned long TIC_MIN=4000,TIC_MAX=9000;
const unsigned long TIC_DUR=400;

// castigo: se agacha
const float CAB_CASTIGO=-20;
const float VEL_CASTIGO=25;

// trackeo: si la mano se va a la orilla de la imagen, la cabeza voltea hasta centrarla.
// usa la x,y que lee la xiao, asi no espera a la wio
const int CAM_CX=120,CAM_CY=125;// centro de la imagen (mismo rango que la wio)
const float CAM_MX=90,CAM_MY=95;// distancia del centro a la orilla
const float UMBRAL_TRACK=0.25;// zona del centro donde no se mueve
const float VEL_TRACK=30;
const float VEL_CAB_TRACK=25;
const float FILTRO_TRACK=0.15;// segundos, suaviza los brincos de la deteccion
const unsigned long T_MANO_VIEJA=300;// si no ve la mano en este tiempo deja de seguirla
const unsigned long T_QUIETO=2000;// al perder la mano espera antes de volver a libre
const float ANT_TRACK=-8;// antenas un poco adelante, como poniendo atencion

// juego
const float VEL_JUEGO=30;

// aceleraciones para que arranque y frene suave sin forzar las piezas
const float ACEL_CAB=60;
const float ACEL_ANT=600;
const float VEL_ANT=90;
const float VEL_ANT_RAP=150;
const unsigned long T_SIN_WIO=1000;// sin datos de la wio en este tiempo vuelve al centro

// cuanto gira cada servo desde 90 para cada cabeceo (filas) y giro (columnas -10,-5,0,5,10),
// sacado del ensamble en freecad
const float CAB_T[9]={-20,-15,-10,-5,0,5,10,15,18};
const float SERVO_ABAJO_T[9][5]={
  {26.5,34.5,43.2,53.2,66.7},
  {14.6,22.4,30.5,39.3,49.9},
  {3.7,11.4,19.3,27.7,37.2},
  {-6.6,1.3,9.2,17.5,26.5},
  {-16.4,-8.1,0.0,8.3,17.3},
  {-25.7,-17.0,-8.6,-0.0,9.0},
  {-34.6,-25.4,-16.5,-7.7,1.5},
  {-43.1,-33.2,-23.9,-14.8,-5.3},
  {-48.1,-37.8,-28.1,-18.7,-9.1}
};
const float SERVO_ARRIBA_T[9][5]={
  {65.1,51.0,40.3,30.9,21.9},
  {50.2,38.7,29.1,20.2,11.5},
  {38.0,27.8,18.7,10.1,1.5},
  {27.3,17.8,9.1,0.6,-8.1},
  {17.8,8.6,0.0,-8.5,-17.3},
  {9.0,0.1,-8.6,-17.2,-26.2},
  {1.0,-8.0,-16.7,-25.5,-34.9},
  {-6.5,-15.5,-24.4,-33.4,-43.3},
  {-10.7,-19.8,-28.8,-38.1,-48.2}
};

// lo que llega de la wio
int modo=0,reac=0;
float ojoX=0,ojoY=0;// -1 a 1
unsigned long tWio=0;
int rxPaso=0;
uint8_t rxB[4];

// donde esta la cabeza, su vel y a donde va
float cab=0,giro=0,ant=0;
float vCab=0,vGiro=0,vAnt=0;
float trackCab=0,trackGiro=0;
float ojoFX=0,ojoFY=0;// mano filtrada (trackeo)
float quietoCab=0,quietoGiro=0;// donde se queda al perder la mano
unsigned long quietoHasta=0;

int modoAnt=-2,reacAnt=0;
unsigned long tServo=0,tReac=0;
unsigned long tProxCentro=0,centrarHasta=0;
unsigned long tProxTic=0,ticHasta=0;
int ticDir=1;

// la libreria no va en us sino en pasos de 1.22us
// cuello: 410=500us (0°) y 2048=2500us (180°), asi 90 si es el centro de verdad
int dutyCuello(float g){
  return round(410+g*(2048-410)/180.0);
}
// las antenas se armaron con 500-2500, se deja asi para que 90 siga siendo vertical
int dutyAntena(float g){
  return round(500+g*(2500-500)/180.0);
}

// cuanto gira un servo para un cabeceo y giro, interpolando en la tabla (idea de claude)
float tabla(const float T[9][5],float c,float g){
  c=constrain(c,-20.0f,18.0f);
  g=constrain(g,-10.0f,10.0f);
  int i=0;
  while(i<7&&c>CAB_T[i+1]){
    i++;
  }
  float fc=(c-CAB_T[i])/(CAB_T[i+1]-CAB_T[i]);
  float gi=(g+10)/5.0f;
  int j=(int)gi;
  if(j>3){
    j=3;
  }
  float fg=gi-j;
  float a=T[i][j]+(T[i][j+1]-T[i][j])*fg;
  float b=T[i+1][j]+(T[i+1][j+1]-T[i+1][j])*fg;
  return a+(b-a)*fc;
}

// muy agachada el mecanismo ya no deja voltear tanto
float limGiro(float c){
  if(c>=-15){
    return GIRO_MAX;
  }
  return min(GIRO_MAX,5+(c+20)*(GIRO_MAX-5)/5);// 10 en -15, 5 en -20
}

// mismo truco del 255 que usa la wio para leer al xiao
void leerWio(){
  while(Serial1.available()>0){
    int b=Serial1.read();
    if(b==255){
      rxPaso=1;
    }
    else if(rxPaso>=1&&rxPaso<=4){
      rxB[rxPaso-1]=b;
      rxPaso++;
      if(rxPaso==5){
        if(rxB[0]<=3){
          modo=rxB[0];
          reac=rxB[1];
          ojoX=constrain((rxB[2]-120)/120.0f,-1.0f,1.0f);
          ojoY=constrain((rxB[3]-80)/80.0f,-1.0f,1.0f);
          tWio=millis();
        }
        rxPaso=0;
      }
    }
  }
}

// lleva act hacia obj sin pasarse de vmax y con acel limitada, asi arranca y frena suave
// vFrenar es la vel maxima con la que todavia alcanza a parar justo en obj (idea de claude)
void mover(float &act,float &vel,float obj,float vmax,float acel,float dt){
  float dif=obj-act;
  float vFrenar=sqrtf(2*acel*fabsf(dif));
  float vQuiere=min(vmax,vFrenar);
  if(dif<0){
    vQuiere=-vQuiere;
  }
  if(vel<vQuiere){
    vel=min(vel+acel*dt,vQuiere);
  }
  else{
    vel=max(vel-acel*dt,vQuiere);
  }
  act+=vel*dt;
  if(fabsf(obj-act)<0.05f&&fabsf(vel)<=acel*dt){
    act=obj;
    vel=0;
  }
}

void escribirServos(){
  cab=constrain(cab,CAB_MIN,CAB_MAX);
  float lg=limGiro(cab);
  giro=constrain(giro,-lg,lg);
  float a=constrain(ant,-ANT_MAX,ANT_MAX);

  float s1=tabla(SERVO_ABAJO_T,cab,giro);
  float s2=tabla(SERVO_ARRIBA_T,cab,giro);
  cuelloAbajo.writeDuty(dutyCuello(90+SIGNO_CUELLO*s1));
  cuelloArriba.writeDuty(dutyCuello(90-SIGNO_CUELLO*s2));// en espejo

  // las antenas juntas, + es para atras, la der va en espejo
  antenaIzq.writeDuty(dutyAntena(90+SIGNO_ANTENAS*a));
  antenaDer.writeDuty(dutyAntena(90-SIGNO_ANTENAS*a));
}

void moverServos(){
  leerWio();
  unsigned long ahora=millis();
  if(ahora-tServo<15){
    return;// cada 15ms, sin delay
  }
  float dt=(ahora-tServo)/1000.0f;
  tServo=ahora;
  if(dt>0.1f){
    dt=0.1f;
  }

  int m=(tWio!=0&&ahora-tWio<T_SIN_WIO)?modo:-1;// -1 = no llega nada de la wio

  // al cambiar de modo se reinician sus tiempos
  if(m!=modoAnt){
    // si perdio la mano en trackeo no se regresa de golpe, espera tantito
    if(modoAnt==2&&m==0){
      quietoHasta=ahora+T_QUIETO;
      quietoCab=cab;
      quietoGiro=giro;
    }
    if(m==2){
      ojoFX=0;// el filtro arranca del centro para que empiece tranquilo
      ojoFY=0;
    }
    modoAnt=m;
    tProxCentro=ahora+random(CENTRO_MIN,CENTRO_MAX);
    centrarHasta=0;
    tProxTic=ahora+random(TIC_MIN,TIC_MAX);
    ticHasta=0;
    trackCab=cab;// el trackeo empieza de donde este la cabeza
    trackGiro=giro;
    reacAnt=0;
  }

  float cabObj=0,giroObj=0,antObj=0;
  float vMax=VEL_LIBRE,vAntMax=VEL_ANT;

  if(m==0){
    // libre: se inclina tantito hacia donde miran los ojos y de vez en cuando se queda de frente
    if(ahora>=tProxCentro){
      centrarHasta=ahora+random(CENTRO_DUR_MIN,CENTRO_DUR_MAX);
      tProxCentro=centrarHasta+random(CENTRO_MIN,CENTRO_MAX);
    }
    if(ahora<quietoHasta){
      cabObj=quietoCab;// acaba de perder la mano, espera por si vuelve
      giroObj=quietoGiro;
    }
    else if(ahora<centrarHasta){
      cabObj=0;
      giroObj=0;
    }
    else{
      cabObj=-ojoY*CAB_LIBRE;// ojoY negativo es ojos arriba
      giroObj=SIGNO_GIRO*ojoX*GIRO_LIBRE;
    }
    // de repente las antenitas hacia adelante o hacia atras y regresan
    if(ahora>=tProxTic){
      ticHasta=ahora+TIC_DUR;
      ticDir=random(0,2)?1:-1;
      tProxTic=ahora+random(TIC_MIN,TIC_MAX);
    }
    antObj=(ahora<ticHasta)?ticDir*ANT_TIC:0;
    vMax=VEL_LIBRE;
    vAntMax=VEL_ANT_RAP;
  }
  else if(m==1){
    // castigo: se agacha y las antenas todo lo que puedan hacia atras
    cabObj=CAB_CASTIGO;
    giroObj=0;
    antObj=ANT_MAX;
    vMax=VEL_CASTIGO;
  }
  else if(m==2){
    // trackeo: entre mas lejos del centro este la mano mas rapido voltea, hasta que vuelve al centro
    bool manoNueva=(ahora-tDet)<T_MANO_VIEJA;
    if(manoNueva){
      // igual que los ojos de la wio: x en espejo, y para abajo positiva
      float mx=constrain(-(x-CAM_CX)/CAM_MX,-1.0f,1.0f);
      float my=constrain((y-CAM_CY)/CAM_MY,-1.0f,1.0f);
      float k=min(1.0f,dt/FILTRO_TRACK);
      ojoFX+=(mx-ojoFX)*k;
      ojoFY+=(my-ojoFY)*k;
    }
    float ex=0,ey=0;
    if(ojoFX>UMBRAL_TRACK){
      ex=ojoFX-UMBRAL_TRACK;
    }
    if(ojoFX<-UMBRAL_TRACK){
      ex=ojoFX+UMBRAL_TRACK;
    }
    if(ojoFY>UMBRAL_TRACK){
      ey=ojoFY-UMBRAL_TRACK;
    }
    if(ojoFY<-UMBRAL_TRACK){
      ey=ojoFY+UMBRAL_TRACK;
    }
    if(manoNueva){
      trackGiro+=SIGNO_TRACK_X*SIGNO_GIRO*ex/(1-UMBRAL_TRACK)*VEL_TRACK*dt;
      trackCab+=-SIGNO_TRACK_Y*ey/(1-UMBRAL_TRACK)*VEL_TRACK*dt;
    }
    trackCab=constrain(trackCab,CAB_MIN,CAB_MAX);
    float lg=limGiro(trackCab);
    trackGiro=constrain(trackGiro,-lg,lg);
    cabObj=trackCab;
    giroObj=trackGiro;
    antObj=ANT_TRACK;
    vMax=VEL_CAB_TRACK;
  }
  else if(m==3){
    // jugando: quieta, solo reacciona al resultado y regresa
    if(reac!=reacAnt){
      reacAnt=reac;
      tReac=ahora;
    }
    float t=(ahora-tReac)/1000.0f;
    if(reac==1){
      // ganó PIXEL, sube la cabeza contenta y aletea las antenas
      cabObj=8;
      antObj=(((int)(t/0.25f))%2==0)?-ANT_TIC:ANT_TIC;
      vAntMax=VEL_ANT_RAP;
    }
    else if(reac==2){
      // perdió, se agacha triste con las antenas atras
      cabObj=-15;
      antObj=ANT_MAX;
    }
    else if(reac==3){
      // empate, ladea la cabeza de un lado al otro como pensando
      if(t<1.0f){
        giroObj=6;
      }
      else if(t<2.0f){
        giroObj=-6;
      }
      else{
        giroObj=0;
      }
    }
    vMax=VEL_JUEGO;
  }
  else{
    // no llega nada de la wio, de frente y despacio
    vMax=15;
  }

  mover(cab,vCab,cabObj,vMax,ACEL_CAB,dt);
  mover(giro,vGiro,giroObj,vMax,ACEL_CAB,dt);
  mover(ant,vAnt,antObj,vAntMax,ACEL_ANT,dt);
  escribirServos();
}


void setup() {
  Serial1.begin(115200, SERIAL_8N1, 44, 43);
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

  // los servos empiezan con la cabeaza nivelada y las antenas derechas
 
  cuelloAbajo.attach(D1,0,0,180,410,2048);
  cuelloArriba.attach(D8,1,0,180,410,2048);
  antenaIzq.attach(D10,2,0,180,500,2500);
  antenaDer.attach(D9,3,0,180,500,2500);
  escribirServos();
}

// los servos van en núcleo 1 (loop) y la cámara en el núcleo 0 para que no se estorben
void loop() {
  moverServos();
  vTaskDelay(1);// sin esta pausa se perdian gestos
}
