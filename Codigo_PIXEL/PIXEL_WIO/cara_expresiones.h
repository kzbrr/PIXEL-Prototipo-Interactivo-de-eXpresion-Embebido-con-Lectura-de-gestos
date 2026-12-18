// caras y expresiones
// para agregar una expresion nueva: hacer otra rutina y meterla en RUTINAS[]
#pragma once

enum Ojos{OJO_PASTILLA,OJO_CERRADO,OJO_FELIZ,OJO_ESTRELLA,OJO_BRILLO,OJO_CORAZON,OJO_RISA,OJO_TRISTE,OJO_CONCENTRADA};
enum Boca{BOCA_NADA,BOCA_SONRISA,BOCA_SONRISA_GRANDE,BOCA_O,BOCA_PUNTO,BOCA_D,BOCA_GATO,BOCA_TRISTE,BOCA_LINEA};
const int EXTRA_DESTELLOS=1,EXTRA_NOTAS=2,EXTRA_RUBOR=4,EXTRA_ASTERISCOS=8,EXTRA_NOTA_PX=16;

struct Cuadro{
  Ojos ojos;
  Boca boca;
  bool cejas;
  int extras;
};
bool operator==(const Cuadro &a,const Cuadro &b){
  return a.ojos==b.ojos&&a.boca==b.boca&&a.cejas==b.cejas&&a.extras==b.extras;
}
bool operator!=(const Cuadro &a,const Cuadro &b){
  return !(a==b);
}

// cara de cada modo (jugando usa la de libre)
const Cuadro CARA_LIBRE={OJO_PASTILLA,BOCA_SONRISA,false,0};
const Cuadro CARA_CASTIGO={OJO_TRISTE,BOCA_TRISTE,false,0};
const Cuadro CARA_TRACKEO={OJO_CONCENTRADA,BOCA_SONRISA,true,0};

// expresiones del modo libre, tiempos en ms sacados del video
struct PasoRutina{
  unsigned int t;
  Cuadro c;
};
struct Rutina{
  const PasoRutina *pasos;
  int n;
  unsigned int dur;
  int kVid;// cuadro del video donde empieza, para que los bla suenen igual
};

const PasoRutina R_HABLA[]={// platicando
  {0,{OJO_PASTILLA,BOCA_SONRISA,true,0}},
  {340,{OJO_PASTILLA,BOCA_D,true,0}},
  {500,{OJO_PASTILLA,BOCA_SONRISA_GRANDE,true,0}},
  {670,{OJO_PASTILLA,BOCA_SONRISA,true,0}},
};
const PasoRutina R_FELIZ[]={
  {0,{OJO_FELIZ,BOCA_SONRISA,false,0}},
  {160,{OJO_FELIZ,BOCA_PUNTO,false,0}},
  {330,{OJO_FELIZ,BOCA_D,false,0}},
  {660,{OJO_FELIZ,BOCA_SONRISA_GRANDE,false,0}},
  {830,{OJO_FELIZ,BOCA_PUNTO,false,0}},
  {1160,{OJO_FELIZ,BOCA_D,false,0}},
  {1330,{OJO_FELIZ,BOCA_SONRISA,false,0}},
};
const PasoRutina R_ESTRELLA[]={
  {0,{OJO_ESTRELLA,BOCA_SONRISA,true,0}},
  {340,{OJO_ESTRELLA,BOCA_D,true,0}},
  {500,{OJO_ESTRELLA,BOCA_O,true,0}},
  {670,{OJO_ESTRELLA,BOCA_SONRISA,true,0}},
};
const PasoRutina R_CORAZON[]={
  {0,{OJO_CERRADO,BOCA_D,true,0}},
  {170,{OJO_CORAZON,BOCA_O,true,0}},
  {500,{OJO_CORAZON,BOCA_SONRISA_GRANDE,true,0}},
  {670,{OJO_CORAZON,BOCA_O,true,0}},
  {830,{OJO_CORAZON,BOCA_D,true,0}},
  {1170,{OJO_CORAZON,BOCA_SONRISA_GRANDE,true,0}},
  {1500,{OJO_CORAZON,BOCA_SONRISA,true,0}},
};
const PasoRutina R_BRILLO[]={
  {0,{OJO_BRILLO,BOCA_D,true,EXTRA_RUBOR|EXTRA_DESTELLOS}},
  {340,{OJO_BRILLO,BOCA_O,true,EXTRA_RUBOR|EXTRA_DESTELLOS}},
  {670,{OJO_BRILLO,BOCA_D,true,EXTRA_RUBOR|EXTRA_DESTELLOS|EXTRA_NOTAS}},
};
const PasoRutina R_RISA[]={// > <
  {0,{OJO_RISA,BOCA_GATO,false,EXTRA_RUBOR|EXTRA_DESTELLOS|EXTRA_NOTAS|EXTRA_NOTA_PX}},
  {500,{OJO_RISA,BOCA_GATO,false,EXTRA_ASTERISCOS|EXTRA_NOTA_PX}},
  {1170,{OJO_RISA,BOCA_GATO,false,0}},
};

// duracion total contando la ultima cara
#define RUTINA(r,dur,cuadro) {r,sizeof(r)/sizeof(r[0]),dur,cuadro}
const Rutina RUTINAS[]={
  RUTINA(R_HABLA,1000,9),RUTINA(R_FELIZ,1660,2),RUTINA(R_ESTRELLA,1170,13),
  RUTINA(R_CORAZON,1830,17),RUTINA(R_BRILLO,1500,24),RUTINA(R_RISA,1670,27),
};
const int N_RUTINAS=sizeof(RUTINAS)/sizeof(RUTINAS[0]);

// ms que tarda cada parte en irse (y lo mismo en llegar)
const float T_OJOS=90,T_BOCA=60,T_CEJAS=110,T_CEJAS_MOVER=140,T_EXTRAS=160;

const unsigned long AVISO=160;// lo que tardan los extras en irse

const float CONCENTRA_CIERRE=0.85;// trackeo: cierra hasta 85%
const float CONCENTRA_ESPERA=350,CONCENTRA_DURA=500;
const float T_DESCARGA=110;// ms x rayita
const float OJO_IZQ_X=84,OJO_DER_X=236,OJOS_Y=124;
const float BOCA_X=160,BOCA_Y=202;
const float ALTURA_CEJAS[]={54,86,81,50,50,64,72,72,54};// mismo orden q Ojos

unsigned long tCara=0;
Cuadro act=CARA_LIBRE,ant=CARA_LIBRE,sig=CARA_LIBRE;
bool haySig=false;
unsigned long tIni=0,tFin=0;
unsigned long tParpadeo=0;
const Cuadro *cBase=&CARA_LIBRE;// a la q regresa despues de una expresion

const Rutina *rut=nullptr;
int rPaso=0;
unsigned long rIni=0;

void sonidoCambio(const Cuadro &q,const Cuadro &qa,int cuadro);

// la cara llega en 'cuando', antes de eso lo que cambia se va desvaneciendo
void pedir(const Cuadro &c,unsigned long cuando){
  if(haySig?sig==c:act==c){
    return;
  }
  sig=c;
  haySig=true;
  tFin=max(cuando,tCara);
}
void pedir(const Cuadro &c){
  pedir(c,tCara+AVISO);
}

void iniRut(int i){
  rut=&RUTINAS[i];
  rPaso=0;
  rIni=tCara+AVISO;
  haySig=false;
  pedir(rut->pasos[0].c,rIni);
  if(!haySig){
    rut=nullptr;
  }
}
void cancRut(){
  rut=nullptr;
}
bool enRut(){
  return rut!=nullptr;
}

// sin transicion, para entrar/salir de jugando
void caraYa(const Cuadro &c){
  act=ant=c;
  haySig=false;
  tIni=tCara-1000;
  rut=nullptr;
}

void parpadear(){
  tParpadeo=tCara;
}

void avanzar(unsigned long ahora){
  tCara=ahora;
  while(haySig&&tCara>=tFin){
    ant=act;
    act=sig;
    tIni=tFin;
    haySig=false;
    sonidoCambio(act,ant,rut?rut->kVid+rPaso:0);

    // si un paso repite la cara, pedir() no hace nada y se quedaba atorada, por eso el while
    while(rut&&!haySig){
      if(rPaso+1<rut->n){
        rPaso++;
        pedir(rut->pasos[rPaso].c,rIni+rut->pasos[rPaso].t);
      }
      else if(rPaso+1==rut->n){
        rPaso++;
        pedir(*cBase,rIni+rut->dur);
      }
      else{
        rut=nullptr;
      }
    }
  }
}

// smoothstep
inline float suave(float f){
  f=f<0?0:(f>1?1:f);
  return f*f*(3-2*f);
}

// parpadeo de ~360ms, cierra hasta 20% como en el video
float apertura(){
  long dt=(long)(tCara-tParpadeo);
  if(dt<0||dt>400){
    return 1;
  }
  float d=(dt-180.0f)/60.0f;
  return 1.0f-0.8f*expf(-d*d);
}

// cada parte hace su transicion aparte, si solo cambia la boca los ojos ni se mueven
enum Parte{P_OJOS,P_CEJAS,P_BOCA,P_RUBOR,P_NOTA_PX,P_DESTELLOS,P_NOTAS,P_ASTERISCOS,N_PARTES};
int clave(int p,const Cuadro &q){
  switch(p){
    case P_OJOS:
      return q.ojos;
    case P_CEJAS:
      return q.cejas?1:-1;
    case P_BOCA:
      return q.boca==BOCA_NADA?-1:q.boca;
    case P_RUBOR:
      return (q.extras&EXTRA_RUBOR)?1:-1;
    case P_NOTA_PX:
      return (q.extras&EXTRA_NOTA_PX)?1:-1;
    case P_DESTELLOS:
      return (q.extras&EXTRA_DESTELLOS)?1:-1;
    case P_NOTAS:
      return (q.extras&EXTRA_NOTAS)?1:-1;
    default:
      return (q.extras&EXTRA_ASTERISCOS)?1:-1;
  }
}
const float T_PARTE[N_PARTES]={T_OJOS,T_CEJAS,T_BOCA,T_EXTRAS,T_EXTRAS,T_EXTRAS,T_EXTRAS,T_EXTRAS};

const Sprite *spriteBoca(Boca b){
  switch(b){
    case BOCA_SONRISA:
      return &spBocaSonrisa;
    case BOCA_SONRISA_GRANDE:
      return &spBocaSonrisaGrande;
    case BOCA_O:
      return &spBocaO;
    case BOCA_PUNTO:
      return &spBocaPunto;
    case BOCA_D:
      return &spBocaD;
    case BOCA_GATO:
      return &spBocaGato;
    case BOCA_TRISTE:
      return &spBocaTriste;
    case BOCA_LINEA:
      return &spBocaLinea;
    default:
      return nullptr;
  }
}

// izq normal, der reflejado
void par(const Sprite *sp,float xIzq,float y,float sx=1,float sy=1,float alfa=1,int version=0){
  poner(sp,xIzq,y,sx,sy,alfa,false,version);
  poner(sp,320-xIzq,y,sx,sy,alfa,true,version);
}

// 0 cian 1 rojo 2 verde 3 magenta
int tinte(Ojos o){
  return jugando?3:(o==OJO_TRISTE?1:(o==OJO_CONCENTRADA?2:0));
}

float nivelBat(){
  if(act.ojos==OJO_TRISTE){
    return max(0.0f,5-(tCara-tIni)/T_DESCARGA);
  }
  return 5;
}

// f[parte]: 0 = ya se fue, 1 = completa
void armarCara(){
  const Cuadro &q=act,&qa=ant,&qs=sig;
  float t=tCara;
  float f[N_PARTES];
  for(int p=0;p<N_PARTES;p++){
    int c=clave(p,q);
    float abre=(clave(p,qa)!=c)?(tCara-tIni)/T_PARTE[p]:1;
    float cierra=(haySig&&clave(p,qs)!=c)?((long)(tFin-tCara))/T_PARTE[p]:1;
    f[p]=min(1.0f,min(abre,cierra));
    if(f[p]<0){
      f[p]=0;
    }
  }
  nInst=0;

  // nombre y bateria siempre fijos
  enMini=false;
  fDesp=0;
  const Sprite *etiq[4]={&spEtiquetaLibre,&spEtiquetaCastigo,&spEtiquetaTrackeo,&spEtiquetaJugando};
  poner(etiq[tinte(q.ojos)],14,11);

  float nb=nivelBat();
  for(int i=0;i<5;i++){
    float a=nb-i;
    a=a<0?0:(a>1?1:a);
    poner(&spBateria,264.5f+i*7.2f,19,1,1,a);
  }
  enMini=jugando;

  // ojos: se cierran y abren ya con la forma nueva
  fDesp=1;
  float e=suave(f[P_OJOS]);
  float cierre=0.2f+0.8f*e;
  const float X=OJO_IZQ_X,Y=OJOS_Y;
  switch(q.ojos){
    case OJO_PASTILLA:
    case OJO_CONCENTRADA:{
      float a=cierre*(q.ojos==OJO_PASTILLA?apertura():1);
      if(q.ojos==OJO_CONCENTRADA){
        a*=1-(1-CONCENTRA_CIERRE)*suave((tCara-tIni-CONCENTRA_ESPERA)/CONCENTRA_DURA);
      }

      a=roundf(a*200)/200;
      genPastilla(a);
      par(&spPastilla,X,Y,1,1,1,pastVer);

      // pestañas pegadas a la esquina de la pastilla
      float rr=min(12.0f,34*E*a);
      par(&spPestanas,X-13*E+rr,Y-34*E*a+rr,1,max(0.3f,a),1);
      break;
    }
    case OJO_CERRADO:
      par(&spOjoCerrado,X,Y,1,cierre);
      break;
    case OJO_FELIZ:
      par(&spOjoFeliz,X,Y,1,cierre);
      break;
    case OJO_ESTRELLA:
      par(&spOjoEstrella,X,Y,1,cierre);
      break;
    case OJO_RISA:
      par(&spOjoRisa,X,Y,1,cierre);
      break;
    case OJO_BRILLO:{
      par(&spOjoBrillo,X,Y,1,cierre);
      float l=(1.0f+0.10f*sinf(t*0.02f))/1.10f;// late
      par(&spBrilloCentro,X-2*E,Y+2*E*cierre,l,l*cierre);
      break;
    }
    case OJO_CORAZON:{
      float l=(1.0f+0.07f*sinf(t*0.013f))/1.07f;
      par(&spCorazon,X,Y-2*E*cierre,l,l*cierre);
      break;
    }
    case OJO_TRISTE:
      // las rayitas no se reflejan, van igual de los 2 lados
      par(&spOjoTriste,X,Y,1,cierre);
      poner(&spRayitas,X-30,Y+42,1,1,e);
      poner(&spRayitas,320-X+30,Y+42,1,1,e);
      break;
  }

  // si las 2 caras tienen cejas se deslizan en vez de desaparecer
  if(q.cejas){
    float y=ALTURA_CEJAS[q.ojos];
    if(qa.cejas&&ALTURA_CEJAS[qa.ojos]!=y){
      y=ALTURA_CEJAS[qa.ojos]+(y-ALTURA_CEJAS[qa.ojos])*suave((tCara-tIni)/T_CEJAS_MOVER);
    }
    float fc=f[P_CEJAS];
    par(&spCeja,OJO_IZQ_X,y+5,1,0.1f+0.9f*suave(fc),fc);
  }
  if(q.extras&EXTRA_RUBOR){
    par(&spRubor,OJO_IZQ_X-4,OJOS_Y+57,1,1,f[P_RUBOR]);
  }

  // boca se mueve menos, si no parece que se resbala toda la cara
  fDesp=0.4f;
  const Sprite *sb=spriteBoca(q.boca);
  if(sb){
    float fb=f[P_BOCA],s=0.35f+0.65f*suave(fb);
    poner(sb,BOCA_X,BOCA_Y-6+6*s,s,s,0.3f+0.7f*fb);
  }

  // extras no siguen la mirada
  fDesp=0;
  if(q.extras&EXTRA_NOTA_PX){
    poner(&spNota,298,70,1,1,f[P_NOTA_PX]);
  }
  if(q.extras&EXTRA_DESTELLOS){
    const float P[][3]={{28,98,6},{292,98,6},{38,184,4.5f},{282,184,4.5f},{160,118,3.5f},{160,72,3.5f}};
    for(int i=0;i<6;i++){
      float b=0.5f+0.5f*sinf(t*0.009f+i*1.9f);
      const Sprite *sp=P[i][2]>5?&spDestello6:(P[i][2]>4?&spDestello45:&spDestello35);
      float s=(0.8f+0.25f*b)/1.05f;
      poner(sp,P[i][0],P[i][1],s,s,(0.35f+0.65f*b)*f[P_DESTELLOS]);
    }
  }
  if(q.extras&EXTRA_NOTAS){
    const float P[][3]={{136,54,0},{174,50,1},{294,130,1},{64,214,0},{250,214,1}};
    for(int i=0;i<5;i++){
      float fi=((tCara+i*330)%1600)/1600.0f;
      float nf=fi<0.15f?fi/0.15f:(fi>0.8f?(1-fi)/0.2f:1);
      poner(P[i][2]>0?&spNotaDoble:&spNota,P[i][0],P[i][1]-12*fi,1,1,nf*f[P_NOTAS]);
    }
  }
  if(q.extras&EXTRA_ASTERISCOS){
    float b=0.6f+0.4f*sinf(t*0.012f),L=6+3*b;
    int c=min(6,max(0,(int)((L-6)*2)));
    float s=L/(6+0.5f*c);
    par(spAsteriscos[c],OJO_IZQ_X-34,OJOS_Y+48,s,s,f[P_ASTERISCOS]);
  }
  enMini=false;
  fDesp=0;
}

// sonido al llegar la cara, los ojos tienen prioridad
void sonidoCambio(const Cuadro &q,const Cuadro &qa,int cuadro){
  if(q.ojos!=qa.ojos){
    switch(q.ojos){
      case OJO_PASTILLA:
        // al volver de castigo/trackeo no suena
        if(qa.ojos!=OJO_TRISTE&&qa.ojos!=OJO_CONCENTRADA){
          SONAR(S_PASTILLA);
        }
        break;
      case OJO_FELIZ:
        SONAR(S_FELIZ);
        break;
      case OJO_ESTRELLA:
        SONAR(S_ESTRELLA);
        break;
      case OJO_CERRADO:
        SONAR(S_CERRADO);
        break;
      case OJO_CORAZON:
        SONAR(S_CORAZON);
        break;
      case OJO_BRILLO:
        SONAR(S_BRILLO);
        break;
      case OJO_RISA:
        SONAR(S_RISA);
        break;
      case OJO_TRISTE:
        SONAR(S_TRISTE);
        break;
      case OJO_CONCENTRADA:
        SONAR(S_CONCENTRA);
        break;
    }
    return;
  }
  if((q.extras&EXTRA_NOTAS)&&!(qa.extras&EXTRA_NOTAS)){
    SONAR(S_NOTAS);
    return;
  }
  if((q.extras&EXTRA_ASTERISCOS)&&!(qa.extras&EXTRA_ASTERISCOS)){
    SONAR(S_JIJI);
    return;
  }
  if(q.cejas&&!qa.cejas){
    SONAR(S_CEJAS);
    return;
  }

  // bla cuando cambia la boca (si no esta sonando otra cosa)
  if(q.boca!=qa.boca&&snd==nullptr){
    sonar(S_HABLA[cuadro%4],1);
  }
}
