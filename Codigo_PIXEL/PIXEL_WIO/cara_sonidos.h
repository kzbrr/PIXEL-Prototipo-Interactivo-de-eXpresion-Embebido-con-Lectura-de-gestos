// sonidos del buzzer
// cada paso = {f inicial, f final, ms}, si son distintas se desliza. 0 = silencio
// se tocan desde el loop sin delay() para no trabar la animacion
#pragma once

bool SONIDO=true;
struct Paso{
  uint16_t f0,f1,ms;
};
unsigned long tSnd=0;

const Paso S_HOLA[]={{880,880,70},{0,0,40},{1175,1319,110}};
const Paso S_CEJAS[]={{700,1050,110}};// mm?
const Paso S_FELIZ[]={{1047,1047,60},{1319,1319,60},{1568,1568,60},{2093,2093,120}};
const Paso S_PASTILLA[]={{660,660,60},{0,0,30},{880,880,90}};
const Paso S_ESTRELLA[]={{1568,1568,40},{2093,2093,40},{2637,2637,40},{3136,3136,40},{0,0,30},{2093,2637,160}};
const Paso S_CERRADO[]={{1250,700,320}};// awww
const Paso S_CORAZON[]={{440,440,60},{0,0,50},{554,554,90},{0,0,150},{440,440,60},{0,0,50},{554,554,90}};// latido
const Paso S_BRILLO[]={{2093,2093,40},{0,0,30},{2637,2637,40},{0,0,30},{3136,3520,120}};
const Paso S_NOTAS[]={{1047,1047,110},{1319,1319,110},{1568,1568,110},{1319,1319,110},{2093,2093,220}};
const Paso S_RISA[]={{1568,1568,45},{0,0,30},{1760,1760,45},{0,0,30},{1568,1568,45},{0,0,30},{1760,1760,45},{0,0,30},{2093,2349,110}};
const Paso S_JIJI[]={{1319,1319,50},{0,0,30},{1568,1568,70}};
const Paso S_TRISTE[]={{392,370,300},{0,0,70},{370,349,300},{0,0,70},{349,330,300},{0,0,70},
  {330,320,150},{320,340,150},{340,300,150},{300,320,150},{320,262,450}};// wah wah waaa
const Paso S_CONCENTRA[]={{1200,1200,60},{0,0,50},{1200,1200,60},{0,0,50},{1500,2100,260}};// bip bip biiip
const Paso S_HABLA[4][1]={{{784,880,35}},{{880,988,35}},{{988,880,35}},{{1047,988,35}}};

const Paso *snd=nullptr;
int sN=0,sPaso=0;
unsigned long sIni=0;
unsigned int frec=0;

#define SONAR(arr) sonar(arr,sizeof(arr)/sizeof(arr[0]))
void sonar(const Paso *s,int n){
  snd=s;
  sN=n;
  sPaso=0;
  sIni=millis();
}

void actSonido(){
  tSnd=millis();
  unsigned int f=0;
  if(snd&&SONIDO){
    unsigned long dt=millis()-sIni;

    // por si el loop tardo y ya paso mas de un paso
    while(sPaso<sN&&dt>=snd[sPaso].ms){
      dt-=snd[sPaso].ms;
      sIni+=snd[sPaso].ms;
      sPaso++;
    }
    if(sPaso>=sN){
      snd=nullptr;
    }
    else{
      const Paso &p=snd[sPaso];
      f=p.f0+(int)(((long)p.f1-p.f0)*(long)dt/p.ms);
    }
  }

  // tone solo si cambia la frecuencia
  if(f!=frec){
    if(f==0){
      noTone(WIO_BUZZER);
    }
    else{
      tone(WIO_BUZZER,f);
    }
    frec=f;
  }
}
