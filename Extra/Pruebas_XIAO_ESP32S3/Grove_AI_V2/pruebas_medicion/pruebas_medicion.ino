// pruebas de medicion de PIXEL
// sketch aparte, no reemplaza al codigo normal: le sigue mandando el paquete a la wio igual
// y ademas mide y muestra todo en el monitor serie (115200)
// en arduino ide: herramientas -> USB CDC On Boot: Enabled, si no no sale nada en el monitor
//
// comandos (se escriben en el monitor y enter):
//   1 / 2 / 3  -> un ensayo de piedra / papel / tijera (2s para poner la mano y 3s midiendo)
//   L          -> cambia la luz (buena / baja) para los siguientes ensayos
//   f          -> 120s sin mano, cuenta falsos positivos (con y sin el filtro de 2 paquetes)
//   e1/e2/e3   -> 120s con un gesto fijo, cuenta lecturas erroneas y cambios falsos
//   m          -> matrices de confusion y porcentajes
//   x          -> borra todo, h -> ayuda

#include <Seeed_Arduino_SSCMA.h>
SSCMA IA;

// ids del modelo de sensecraft (los mismos que en la wio)
const int PAPEL=0, PIEDRA=1, TIJERA=2, NADA=3;
const char* NOMBRE[]={"papel","piedra","tijera","nada"};
const char* LUZ[]={"buena","baja"};

const int CONFIRMACIONES=2;// igual que la wio
const unsigned long T_SIN_DATOS=1500;// igual que la wio
const unsigned long T_PREPARAR=2000;
const unsigned long T_VENTANA=3000;
const unsigned long T_LARGA=120000;
const bool FILTRO_INVOKE=true;// mismo invoke que el codigo normal
const bool MANDAR_A_WIO=true;

// mismo filtro que la wio, con n=1 es como no tener filtro
struct Filtro{
  int n; int cand=-1; int cuenta=0; int conf=-1; unsigned long tUlt=0; int cambios=0;
  void reset(){cand=-1;cuenta=0;conf=-1;cambios=0;}
  // true si en este paquete se confirmo un gesto nuevo
  bool paquete(int g,unsigned long t){
    if(g==cand){ if(cuenta<1000) cuenta++; } else { cand=g; cuenta=1; }
    tUlt=t;
    if(cuenta>=n && conf!=cand){ conf=cand; cambios++; return true; }
    return false;
  }
  void tiempo(unsigned long t){
    if(conf!=-1 && t-tUlt>=T_SIN_DATOS){ conf=-1; cand=-1; cuenta=0; }
  }
};
Filtro f1{1}, f2{CONFIRMACIONES};

enum Modo{ESPERA,PREPARA,VENTANA,LARGA};
Modo modo=ESPERA;
int luz=0;
int esperado=-1;// -1 en la prueba sin mano
unsigned long tInicio=0;
bool largaSinMano=false;
bool pidiendoFijo=false;

// resultado del ensayo
int detectado=NADA; unsigned long msConf=0, msPrimera=0; bool vioAlgo=false;
long sumaScore=0; int nScore=0;

// contadores de la prueba larga
unsigned long nInv=0, nConMano=0, nErroneos=0, sumaInv=0;

int matriz[2][3][4];// [luz][esperado][detectado]
int nEnsayo=0;

void ayuda(){
  Serial.println(F("\n=== PIXEL pruebas ==="));
  Serial.println(F("1 piedra | 2 papel | 3 tijera | L luz | f sin mano 120 s | e1/e2/e3 gesto fijo 120 s | m resultados | x borrar"));
  Serial.print(F("Luz actual: ")); Serial.println(LUZ[luz]);
  Serial.println(F("CSV ensayos: ensayo,luz,esperado,detectado,correcto,ms_confirmacion,score_medio"));
}

int idDeTecla(char c){ return c=='1'?PIEDRA : c=='2'?PAPEL : c=='3'?TIJERA : -1; }

void empezarEnsayo(int g){
  esperado=g; modo=PREPARA; tInicio=millis();
  Serial.print(F("Pon la mano: ")); Serial.print(NOMBRE[g]); Serial.println(F(" ... (2 s)"));
}

void empezarLarga(bool sinMano,int g){
  largaSinMano=sinMano; esperado=sinMano?-1:g;
  f1.reset(); f2.reset(); nInv=nConMano=nErroneos=sumaInv=0;
  modo=LARGA; tInicio=millis();
  Serial.print(F("Prueba larga 120 s: ")); Serial.println(sinMano?"SIN mano":NOMBRE[g]);
}

void resultados(){
  for(int l=0;l<2;l++){
    int tot=0,ok=0;
    for(int e=0;e<3;e++) for(int d=0;d<4;d++){ tot+=matriz[l][e][d]; if(e==d) ok+=matriz[l][e][d]; }
    if(tot==0) continue;
    Serial.print(F("\nLuz ")); Serial.print(LUZ[l]); Serial.println(F("  (filas: gesto hecho, columnas: detectado)"));
    Serial.println(F("          papel piedra tijera nada | aciertos"));
    for(int e=0;e<3;e++){
      int fila=0; for(int d=0;d<4;d++) fila+=matriz[l][e][d];
      Serial.printf("%-8s %6d %6d %6d %5d | %d/%d (%.0f%%)\n",NOMBRE[e],
        matriz[l][e][0],matriz[l][e][1],matriz[l][e][2],matriz[l][e][3],
        matriz[l][e][e],fila,fila?100.0*matriz[l][e][e]/fila:0.0);
    }
    Serial.printf("Total: %d/%d (%.1f%%)\n",ok,tot,100.0*ok/tot);
  }
}

void leerComandos(){
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'||c=='\r'||c==' ') continue;
    if(pidiendoFijo){ pidiendoFijo=false; int g=idDeTecla(c); if(g>=0) empezarLarga(false,g); continue; }
    if(modo!=ESPERA){ Serial.println(F("(espera a que termine la prueba)")); continue; }
    int g=idDeTecla(c);
    if(g>=0) empezarEnsayo(g);
    else if(c=='L'||c=='l'){ luz=1-luz; Serial.print(F("Luz: ")); Serial.println(LUZ[luz]); }
    else if(c=='f'||c=='F') empezarLarga(true,-1);
    else if(c=='e'||c=='E') pidiendoFijo=true;
    else if(c=='m'||c=='M') resultados();
    else if(c=='x'||c=='X'){ memset(matriz,0,sizeof(matriz)); nEnsayo=0; Serial.println(F("Borrado.")); }
    else ayuda();
  }
}

void setup(){
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, 44, 43);
  IA.begin();
  memset(matriz,0,sizeof(matriz));
  delay(1500);
  ayuda();
}

void loop(){
  leerComandos();

  // una inferencia, igual que el codigo normal
  unsigned long t0=millis();
  int r=IA.invoke(1, FILTRO_INVOKE, false);
  unsigned long ahora=millis();
  int g=-1; int score=0;
  if(r==0 && IA.boxes().size()>0){
    g=IA.boxes()[0].target; score=IA.boxes()[0].score;
    if(MANDAR_A_WIO){
      uint8_t p[4]={255,(uint8_t)constrain(g,0,254),(uint8_t)constrain(IA.boxes()[0].x,0,254),(uint8_t)constrain(IA.boxes()[0].y,0,254)};
      Serial1.write(p,4);
    }
  }

  if(modo==PREPARA){
    if(ahora-tInicio>=T_PREPARAR){
      modo=VENTANA; tInicio=ahora; f2.reset();
      detectado=NADA; msConf=msPrimera=0; vioAlgo=false; sumaScore=0; nScore=0;
      Serial.println(F("midiendo..."));
    }
  }
  else if(modo==VENTANA){
    if(g>=0){
      sumaScore+=score; nScore++;
      if(!vioAlgo){ vioAlgo=true; msPrimera=ahora-tInicio; }
      if(f2.paquete(g,ahora) && detectado==NADA){ detectado=g; msConf=ahora-tInicio; }
    }
    if(ahora-tInicio>=T_VENTANA){
      matriz[luz][esperado][detectado]++; nEnsayo++;
      Serial.printf("%d,%s,%s,%s,%d,%lu,%d\n",nEnsayo,LUZ[luz],NOMBRE[esperado],NOMBRE[detectado],
        detectado==esperado,detectado==NADA?0:msConf,nScore?(int)(sumaScore/nScore):0);
      modo=ESPERA;
    }
  }
  else if(modo==LARGA){
    nInv++; sumaInv+=ahora-t0;
    if(g>=0){
      nConMano++;
      if(largaSinMano || g!=esperado) nErroneos++;
      f1.paquete(g,ahora); f2.paquete(g,ahora);
    }
    f1.tiempo(ahora); f2.tiempo(ahora);
    if(ahora-tInicio>=T_LARGA){
      float seg=(ahora-tInicio)/1000.0;
      Serial.println(F("\n--- Resultado prueba larga ---"));
      Serial.printf("Duracion: %.0f s | inferencias: %lu (%.1f por s) | tiempo medio por inferencia: %lu ms\n",
        seg,nInv,nInv/seg,nInv?sumaInv/nInv:0);
      Serial.printf("Lecturas con mano: %lu | lecturas %s: %lu\n",nConMano,
        largaSinMano?"falsas (no habia mano)":"con gesto equivocado",nErroneos);
      if(largaSinMano){
        Serial.printf("Gestos activados SIN filtro: %d | CON filtro de 2 paquetes: %d\n",f1.cambios,f2.cambios);
      } else {
        // en gesto fijo el primer cambio es el correcto, los demas son falsos
        Serial.printf("Cambios de expresion falsos SIN filtro: %d | CON filtro: %d\n",
          f1.cambios>0?f1.cambios-1:0, f2.cambios>0?f2.cambios-1:0);
      }
      modo=ESPERA;
    }
  }
  else {
    f2.tiempo(ahora);
  }
  vTaskDelay(1);
}
