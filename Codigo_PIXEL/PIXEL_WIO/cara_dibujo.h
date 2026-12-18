// dibujo de la cara
// todo es brillo (0-255) y la paleta le pone el color del modo, asi cambiar de color no es redibujar
// solo se manda a la pantalla lo que cambio vs el cuadro anterior (mandar todo es lento)
#pragma once
#include "TFT_eSPI.h"
#include "sprites_cara.h"

TFT_eSPI tft;

// glow de lo q se dibuja aqui, los sprites ya traen el suyo
const float RESPLANDOR=0.32;
const float ALC_RESP=6.0;
const float NIVEL=0.86;// arriba de esto ya es casi blanco
const float E=46.0f/34.0f;// escala de los ojos vs la v7
const float MINI=0.45f,MINI_X=174,MINI_Y=130;// cara chiquita de jugando

const int ANCHO=320,ALTO=240,FRANJA=16;

// se arma x franjas de 16 filas, la pantalla entera no cabe bien en ram
uint16_t linea[ANCHO*FRANJA];
uint8_t buf[ANCHO*FRANJA];
uint8_t I[ALTO][ANCHO];// fondo fijo
uint16_t COLOR[256];
float tResp[64];

bool jugando=false;
bool enMini=false;

// a donde mira (px). fDesp = cuanto le toca a lo que se esta poniendo (ojos 1, boca 0.4, hud 0)
float despX=0,despY=0;
float fDesp=0;

struct Inst{
  const Sprite *sp;
  float cx,cy,sx,sy,alfa;
  bool espejo;
  int version;
  int x0,y0,x1,y1;
};

void mientrasDibuja();// en el .ino

// dibujo suavizado con funciones de distancia (negativo adentro, positivo afuera)
// ya solo lo usan el hud y los ojos de pastilla, lo demas viene en sprites_cara.h
enum Modo{MODO_SUMAR,MODO_PINTAR};
Modo modo=MODO_SUMAR;

template<typename F>
void pintar(float x0,float y0,float x1,float y1,float nivel,F dist){
  float m=(modo==MODO_SUMAR&&RESPLANDOR>0)?ALC_RESP:1.5f;
  int ax=max(0,(int)(x0-m)),ay=max(0,(int)(y0-m));
  int bx=min(ANCHO-1,(int)(x1+m)+1),by=min(ALTO-1,(int)(y1+m)+1);
  if(bx<ax||by<ay){
    return;
  }
  for(int y=ay;y<=by;y++){
    for(int x=ax;x<=bx;x++){
      float d=dist(x+0.5f,y+0.5f);
      float cub=d<=-0.5f?1.0f:(d>=0.5f?0.0f:0.5f-d);
      if(modo==MODO_PINTAR){
        if(cub>0){
          uint8_t &p=I[y][x];
          p=p+(nivel*255-p)*cub;
        }
        continue;
      }
      float v=cub*nivel;
      if(d>0&&d<ALC_RESP){
        float g=nivel*RESPLANDOR*tResp[(int)(d*63/ALC_RESP)];
        if(g>v){
          v=g;
        }
      }
      uint8_t b=v*255;
      if(b>I[y][x]){
        I[y][x]=b;
      }
    }
  }
}

inline float largo(float x,float y){
  return sqrtf(x*x+y*y);
}
inline float dSegmento(float px,float py,float ax,float ay,float bx,float by,float *h=nullptr){
  float ex=bx-ax,ey=by-ay,wx=px-ax,wy=py-ay;
  float k=(wx*ex+wy*ey)/(ex*ex+ey*ey+1e-9f);
  k=k<0?0:(k>1?1:k);
  if(h){
    *h=k;
  }
  return largo(wx-ex*k,wy-ey*k);
}
inline float dElipse(float px,float py,float cx,float cy,float rx,float ry){
  float x=px-cx,y=py-cy;
  float k0=largo(x/rx,y/ry),k1=largo(x/(rx*rx),y/(ry*ry));
  if(k1<1e-6f){
    return -min(rx,ry);
  }
  return k0*(k0-1)/k1;
}
inline float dCaja(float px,float py,float cx,float cy,float hw,float hh,float r){
  float qx=fabsf(px-cx)-hw+r,qy=fabsf(py-cy)-hh+r;
  return largo(max(qx,0.0f),max(qy,0.0f))+min(max(qx,qy),0.0f)-r;
}
float dPoligono(const float *vx,const float *vy,int n,float px,float py){
  float d=(px-vx[0])*(px-vx[0])+(py-vy[0])*(py-vy[0]),s=1;
  for(int i=0,j=n-1;i<n;j=i,i++){
    float ex=vx[j]-vx[i],ey=vy[j]-vy[i],wx=px-vx[i],wy=py-vy[i];
    float h=(wx*ex+wy*ey)/(ex*ex+ey*ey);
    h=h<0?0:(h>1?1:h);
    float bx=wx-ex*h,by=wy-ey*h;
    d=min(d,bx*bx+by*by);
    bool c1=py>=vy[i],c2=py<vy[j],c3=ex*wy>ey*wx;
    if((c1&&c2&&c3)||(!c1&&!c2&&!c3)){
      s=-s;
    }
  }
  return s*sqrtf(d);
}

// varias de estas ya no se usan (eran para generar los sprites), las deje x si acaso
const int MAX_P=48;
float PX[MAX_P],PY[MAX_P],PR[MAX_P];
int nP=0;

// linea por los puntos PX/PY con grosor PR, todos los tramos juntos p/ que las uniones salgan redondas
float SX0[MAX_P],SX1[MAX_P],SY0[MAX_P],SY1[MAX_P];
void trazar(float nivel){
  float x0=1e9,y0=1e9,x1=-1e9,y1=-1e9,rm=0;
  for(int i=0;i<nP;i++){
    x0=min(x0,PX[i]);
    y0=min(y0,PY[i]);
    x1=max(x1,PX[i]);
    y1=max(y1,PY[i]);
    rm=max(rm,PR[i]);
  }
  float m=rm+ALC_RESP+1;
  for(int i=0;i+1<nP;i++){
    SX0[i]=min(PX[i],PX[i+1])-m;
    SX1[i]=max(PX[i],PX[i+1])+m;
    SY0[i]=min(PY[i],PY[i+1])-m;
    SY1[i]=max(PY[i],PY[i+1])+m;
  }
  int n=nP;
  pintar(x0-rm,y0-rm,x1+rm,y1+rm,nivel,[n](float x,float y){
    float d=1e9;
    for(int i=0;i+1<n;i++){
      if(x<SX0[i]||x>SX1[i]||y<SY0[i]||y>SY1[i]){
        continue;
      }
      float h;
      float s=dSegmento(x,y,PX[i],PY[i],PX[i+1],PY[i+1],&h);
      d=min(d,s-(PR[i]+(PR[i+1]-PR[i])*h));
    }
    return d;
  });
}
void capsula(float ax,float ay,float bx,float by,float r,float nivel=NIVEL){
  nP=2;
  PX[0]=ax;
  PY[0]=ay;
  PX[1]=bx;
  PY[1]=by;
  PR[0]=PR[1]=r;
  trazar(nivel);
}
// grados, 0 derecha 90 abajo. rMedio>r = mas gordo en medio (cejas)
void arco(float cx,float cy,float rx,float ry,float a0,float a1,float r,float nivel=NIVEL,float rMedio=-1){
  if(rMedio<0){
    rMedio=r;
  }
  int n=min(MAX_P,4+(int)(fabsf(a1-a0)/7));
  for(int i=0;i<n;i++){
    float u=(float)i/(n-1),a=(a0+(a1-a0)*u)*DEG_TO_RAD;
    PX[i]=cx+rx*cosf(a);
    PY[i]=cy+ry*sinf(a);
    PR[i]=r+(rMedio-r)*sinf(u*PI);
  }
  nP=n;
  trazar(nivel);
}
void curva(float x0,float y0,float cx,float cy,float x1,float y1,float r,float nivel=NIVEL){// bezier
  int n=12;
  for(int i=0;i<n;i++){
    float u=(float)i/(n-1),a=(1-u)*(1-u),b=2*u*(1-u),c=u*u;
    PX[i]=a*x0+b*cx+c*x1;
    PY[i]=a*y0+b*cy+c*y1;
    PR[i]=r;
  }
  nP=n;
  trazar(nivel);
}
void elipse(float cx,float cy,float rx,float ry,float nivel=NIVEL){
  pintar(cx-rx,cy-ry,cx+rx,cy+ry,nivel,[=](float x,float y){
    return dElipse(x,y,cx,cy,rx,ry);
  });
}
void anillo(float cx,float cy,float rx,float ry,float grosor,float nivel=NIVEL){
  pintar(cx-rx-grosor,cy-ry-grosor,cx+rx+grosor,cy+ry+grosor,nivel,
      [=](float x,float y){
    return fabsf(dElipse(x,y,cx,cy,rx,ry))-grosor/2;
  });
}
void caja(float cx,float cy,float hw,float hh,float r,float nivel=NIVEL){
  pintar(cx-hw,cy-hh,cx+hw,cy+hh,nivel,[=](float x,float y){
    return dCaja(x,y,cx,cy,hw,hh,r);
  });
}
void marcoCaja(float cx,float cy,float hw,float hh,float r,float grosor,float nivel=NIVEL){
  pintar(cx-hw-grosor,cy-hh-grosor,cx+hw+grosor,cy+hh+grosor,nivel,
      [=](float x,float y){
    return fabsf(dCaja(x,y,cx,cy,hw,hh,r))-grosor/2;
  });
}
// 5 puntas estrella, 4 destello
void estrella(float cx,float cy,int puntas,float rExt,float rInt,float giro,float red,float nivel){
  static float vx[10],vy[10];
  int n=puntas*2;
  for(int k=0;k<n;k++){
    float a=(giro-90+k*180.0f/puntas)*DEG_TO_RAD,r=(k%2==0)?rExt:rInt;
    vx[k]=cx+r*cosf(a);
    vy[k]=cy+r*sinf(a);
  }
  pintar(cx-rExt,cy-rExt,cx+rExt,cy+rExt,nivel,[=](float x,float y){
    return dPoligono(vx,vy,n,x,y)-red;
  });
}
void destello(float cx,float cy,float s,float nivel){
  estrella(cx,cy,4,s,s*0.28f,0,0.4f,nivel);
}
void corazon(float cx,float cy,float s,float nivel=NIVEL){// s = medio ancho
  float r=s*0.53f;
  float vx[3]={cx-s*0.97f,cx+s*0.97f,cx},vy[3]={cy-s*0.12f,cy-s*0.12f,cy+s*1.0f};
  pintar(cx-s,cy-s,cx+s,cy+s,nivel,[=](float x,float y){
    float d1=largo(x-(cx-s*0.46f),y-(cy-s*0.3f))-r;
    float d2=largo(x-(cx+s*0.46f),y-(cy-s*0.3f))-r;
    float d3=dPoligono(vx,vy,3,x,y)-0.6f;
    return min(min(d1,d2),d3);
  });
}
void mediaElipse(float cx,float cy,float rx,float ry,float muesca,float nivel=NIVEL){
  pintar(cx-rx,cy-2,cx+rx,cy+ry,nivel,[=](float x,float y){
    float d=max(dElipse(x,y,cx,cy,rx,ry),(cy-y));
    if(muesca>0){
      d=max(d,muesca-largo(x-cx,y-(cy-muesca*0.35f)));
    }
    return d-0.0f;
  });
}

// hud. letraP y textoPX01 ya no se usan, el nombre ahora es sprite
void letraP(float x,float y,float h,float r){
  nP=0;
  PX[nP]=x;
  PY[nP]=y+h;
  PR[nP++]=r;
  PX[nP]=x;
  PY[nP]=y;
  PR[nP++]=r;
  float b=h*0.29f;
  for(int i=0;i<=8;i++){
    float a=(-90+i*22.5f)*DEG_TO_RAD;
    PX[nP]=x+h*0.33f+b*cosf(a);
    PY[nP]=y+b+b*sinf(a);
    PR[nP++]=r;
  }
  PX[nP]=x;
  PY[nP]=y+2*b;
  PR[nP++]=r;
  trazar(0.82f);
}
void textoPX01(float x,float y){
  const float h=15,r=1.35f,a=h*0.62f,sep=4;
  letraP(x,y,h,r);
  x+=h*0.62f+sep;
  capsula(x,y,x+a,y+h,r,0.82f);
  capsula(x+a,y,x,y+h,r,0.82f);
  x+=a+sep;
  capsula(x,y+h*0.58f,x+a*0.6f,y+h*0.58f,r,0.82f);
  x+=a*0.6f+sep;
  marcoCaja(x+a/2,y+h/2,a/2,h/2,a/2,2*r,0.82f);
  x+=a+sep;
  capsula(x+a*0.55f,y,x+a*0.55f,y+h,r,0.82f);
  capsula(x+a*0.55f,y,x+a*0.1f,y+h*0.28f,r,0.82f);
}

void dibBat(){
  // solo el contorno, las rayitas son sprites pq se descargan
  marcoCaja(279,19,21,8,3,2.2f,0.82f);
  caja(302.5f,19,1.6f,3.5f,1,0.82f);
}

// esquinas y rayitas de adorno
void dibMarco(){
  const float X0=36,Y0=46,X1=284,Y1=222,L=20,r=1.5f;
  capsula(X0,Y0,X0+L,Y0,r,0.82f);
  capsula(X0,Y0,X0,Y0+L,r,0.82f);
  capsula(X1,Y0,X1-L,Y0,r,0.82f);
  capsula(X1,Y0,X1,Y0+L,r,0.82f);
  capsula(X0,Y1,X0+L,Y1,r,0.82f);
  capsula(X0,Y1,X0,Y1-L,r,0.82f);
  capsula(X1,Y1,X1-L,Y1,r,0.82f);
  capsula(X1,Y1,X1,Y1-L,r,0.82f);

  for(int i=0;i<5;i++){
    capsula(20,200+i*5,26,200+i*5,1.0f,0.55f+0.06f*i);
  }
  for(int i=0;i<4;i++){
    capsula(296,204+i*5,304,204+i*5,1.0f,0.75f);
  }
  for(int i=0;i<7;i++){
    capsula(250+i*7,233,254+i*7,227,1.0f,0.75f);
  }
}

// color normal + color de los brillos. rojo y verde como en el codigo viejo, magenta #FD3DB5
const float TINTES[4][6]={{60,232,222,210,255,250},// cian
  {238,40,52,255,190,192},// rojo
  {20,245,60,185,255,195},// verde
  {253,61,181,255,200,238}};// magenta
int palA=-1,palB=-1;
float palMez=-1;
void armarPaleta(int a,int b,float mezcla){
  if(a==palA&&b==palB&&mezcla==palMez){
    return;
  }
  palA=a;
  palB=b;
  palMez=mezcla;
  float T[6];
  for(int j=0;j<6;j++){
    T[j]=TINTES[a][j]+(TINTES[b][j]-TINTES[a][j])*mezcla;
  }
  for(int i=0;i<256;i++){
    float f=i/255.0f,r,g,bl;
    if(f<=0.86f){
      float k=f/0.86f;
      r=T[0]*k;
      g=T[1]*k;
      bl=T[2]*k;
    }
    else{
      float k=(f-0.86f)/0.14f;
      r=T[0]+(T[3]-T[0])*k;
      g=T[1]+(T[4]-T[1])*k;
      bl=T[2]+(T[5]-T[2])*k;
    }
    uint16_t c=tft.color565(r,g,bl);
    COLOR[i]=(c>>8)|(c<<8);// bytes al reves como los pide la pantalla
  }
}

void initColores(){
  armarPaleta(0,0,1);
  for(int i=0;i<64;i++){
    float d=i*ALC_RESP/63;
    tResp[i]=expf(-d/2.2f);
  }
}

// la pastilla se dibuja al momento, estirar un sprite aplasta las esquinas al parpadear
const int PAST_W=52,PAST_H=108;
uint8_t pastPx[PAST_W*PAST_H];
Sprite spPastilla={pastPx,PAST_W,PAST_H,PAST_W/2.0f,PAST_H/2.0f};
int pastVer=-1;

void genPastilla(float a){// a: 1 abierto, 0.2 casi cerrado
  int version=(int)(a*1000);
  if(version==pastVer){
    return;
  }
  pastVer=version;
  float hh=34*E*a,r=min(12.0f,34*E*a);
  for(int y=0;y<PAST_H;y++){
    for(int x=0;x<PAST_W;x++){
      float d=dCaja(x+0.5f,y+0.5f,PAST_W/2.0f,PAST_H/2.0f,13*E,hh,r);
      float cub=d<=-0.5f?1.0f:(d>=0.5f?0.0f:0.5f-d);
      float v=cub*NIVEL;
      if(d>0&&d<ALC_RESP){
        float g=NIVEL*RESPLANDOR*tResp[(int)(d*63/ALC_RESP)];
        if(g>v){
          v=g;
        }
      }
      pastPx[y*PAST_W+x]=v*255;
    }
  }
}

// compositor. posiciones con decimales para que lo lento no brinque de pixel en pixel
const int MAX_INST=40;
Inst inst[MAX_INST],antes[MAX_INST];
int nInst=0,nAntes=0;

void poner(const Sprite *sp,float cx,float cy,float sx=1,float sy=1,float alfa=1,bool espejo=false,int version=0){
  cx+=despX*fDesp;
  cy+=despY*fDesp;
  if(enMini){
    cx=MINI_X+MINI*cx;
    cy=MINI_Y+MINI*cy;
    sx*=MINI;
    sy*=MINI;
  }
  if(nInst>=MAX_INST||alfa<=0.01f||sx<=0.01f*MINI||sy<=0.01f*MINI){
    return;
  }
  Inst &n=inst[nInst];
  n.sp=sp;
  n.cx=cx;
  n.cy=cy;
  n.sx=sx;
  n.sy=sy;
  n.alfa=alfa>1?1:alfa;
  n.espejo=espejo;
  n.version=version;
  float izq=sp->ax*sx,der=(sp->w-sp->ax)*sx;
  if(espejo){
    float tmp=izq;
    izq=der;
    der=tmp;
  }
  n.x0=max(0,(int)floorf(cx-izq)-1);
  n.x1=min(ANCHO-1,(int)ceilf(cx+der)+1);
  n.y0=max(0,(int)floorf(cy-sp->ay*sy)-1);
  n.y1=min(ALTO-1,(int)ceilf(cy+(sp->h-sp->ay)*sy)+1);
  if(n.x0>n.x1||n.y0>n.y1){
    return;
  }
  nInst++;
}

inline float pxSp(const Sprite *s,int c,int r){
  if(c<0||r<0||c>=s->w||r>=s->h){
    return 0;
  }
  return s->px[r*s->w+c];
}
inline float bilineal(const Sprite *s,float u,float v){
  u-=0.5f;
  v-=0.5f;
  float c=floorf(u),r=floorf(v),fu=u-c,fv=v-r;
  int ci=(int)c,ri=(int)r;
  if(fu==0&&fv==0){
    return pxSp(s,ci,ri);
  }
  float a=pxSp(s,ci,ri),b=pxSp(s,ci+1,ri);
  float d=pxSp(s,ci,ri+1),e=pxSp(s,ci+1,ri+1);
  return (a+(b-a)*fu)*(1-fv)+(d+(e-d)*fu)*fv;
}

// donde se enciman 2 sprites gana el mas brillante (si se suman el glow se hace mancha)
void pintarInst(const Inst &n,int x0,int y0,int x1,int y1,int w){
  int ax=max(x0,n.x0),bx=min(x1,n.x1),ay=max(y0,n.y0),by=min(y1,n.y1);
  if(ax>bx||ay>by){
    return;
  }
  const Sprite *s=n.sp;
  float signo=n.espejo?-1:1,isx=signo/n.sx,isy=1/n.sy;
  // encogido una linea delgada se puede perder entre pixeles (pasaba al cerrar los ojos), x eso varias muestras
  // en jugando menos pq iba lento
  int mu=n.sx<0.8f?min(5,(int)ceilf(1/n.sx)):1,mv=n.sy<0.8f?min(5,(int)ceilf(1/n.sy)):1;
  if(jugando){
    mu=max(1,min(mu,(int)(1/n.sx+0.5f)));
    mv=max(1,min(mv,(int)(1/n.sy+0.5f)));
  }
  for(int Y=ay;Y<=by;Y++){
    uint8_t *fila=&buf[(Y-y0)*w];
    float v0=s->ay+((Y+0.5f)-n.cy)*isy;
    for(int X=ax;X<=bx;X++){
      float u0=s->ax+((X+0.5f)-n.cx)*isx;
      float val;
      if(mu==1&&mv==1){
        val=bilineal(s,u0,v0);
      }
      else{
        val=0;
        for(int j=0;j<mv;j++){
          float vv=v0+((j+0.5f)/mv-0.5f)*isy;
          for(int i=0;i<mu;i++){
            float m=bilineal(s,u0+((i+0.5f)/mu-0.5f)*isx,vv);
            if(m>val){
              val=m;
            }
          }
        }
      }
      uint8_t b=val*n.alfa;
      if(b>fila[X-x0]){
        fila[X-x0]=b;
      }
    }
  }
}

// ===== zonas con otro color (solo en el juego) =====
// la cara usa una sola paleta, pa tener textos blancos y botones verde/rojo
// se guardan rectangulos q al mandarse a la pantalla usan otra paleta
uint16_t COLOR_BLANCO[256],COLOR_VERDE[256],COLOR_ROJO[256];
struct Zona{
  int x0,y0,x1,y1;
  const uint16_t *pal;
};
const int MAX_ZONAS=16;
Zona zonas[MAX_ZONAS];
int nZonas=0;

// misma cuenta q armarPaleta pero pa una paleta fija
void llenarPaleta(uint16_t *dst,float r0,float g0,float b0,float r1,float g1,float b1){
  for(int i=0;i<256;i++){
    float f=i/255.0f,r,g,bl;
    if(f<=0.86f){
      float k=f/0.86f;
      r=r0*k;
      g=g0*k;
      bl=b0*k;
    }
    else{
      float k=(f-0.86f)/0.14f;
      r=r0+(r1-r0)*k;
      g=g0+(g1-g0)*k;
      bl=b0+(b1-b0)*k;
    }
    uint16_t c=tft.color565(r,g,bl);
    dst[i]=(c>>8)|(c<<8);
  }
}

void initColoresJuego(){
  llenarPaleta(COLOR_BLANCO,225,225,232,255,255,255);
  llenarPaleta(COLOR_VERDE,TINTES[2][0],TINTES[2][1],TINTES[2][2],TINTES[2][3],TINTES[2][4],TINTES[2][5]);
  llenarPaleta(COLOR_ROJO,TINTES[1][0],TINTES[1][1],TINTES[1][2],TINTES[1][3],TINTES[1][4],TINTES[1][5]);
}

void ponerZona(int x0,int y0,int x1,int y1,const uint16_t *pal){
  if(nZonas>=MAX_ZONAS){
    return;
  }
  zonas[nZonas].x0=max(0,x0);
  zonas[nZonas].y0=max(0,y0);
  zonas[nZonas].x1=min(ANCHO-1,x1);
  zonas[nZonas].y1=min(ALTO-1,y1);
  zonas[nZonas].pal=pal;
  nZonas++;
}

// al borrar un pedazo se quitan las zonas q lo toquen aunq sea la orilla
// si no se quedaban pegadas y pintaban de verde/rojo lo q se escribia despues
void quitarZonas(int x0,int y0,int x1,int y1){
  int k=0;
  for(int i=0;i<nZonas;i++){
    bool toca=zonas[i].x0<=x1&&zonas[i].x1>=x0&&zonas[i].y0<=y1&&zonas[i].y1>=y0;
    if(!toca){
      zonas[k++]=zonas[i];
    }
  }
  nZonas=k;
}

void componer(int x0,int y0,int x1,int y1){
  x0=max(0,x0);
  y0=max(0,y0);
  x1=min(ANCHO-1,x1);
  y1=min(ALTO-1,y1);
  int w=x1-x0+1;
  if(w<=0||y1<y0){
    return;
  }
  int filas=max(1,(ANCHO*FRANJA)/w);
  for(int ya=y0;ya<=y1;ya+=filas){
    int yb=min(y1,ya+filas-1),hh=yb-ya+1;
    for(int j=0;j<hh;j++){
      int fila=ya+j;
      uint8_t base=(fila%3==0)?10:0;// scanlines
      const uint8_t *src=&I[fila][x0];
      uint8_t *dst=&buf[j*w];
      for(int i=0;i<w;i++){
        dst[i]=src[i]>base?src[i]:base;
      }
    }
    for(int k=0;k<nInst;k++){
      pintarInst(inst[k],x0,ya,x1,yb,w);
    }
    for(int i=0;i<w*hh;i++){
      linea[i]=COLOR[buf[i]];
    }
    // lo q cae en una zona se pinta con su paleta
    for(int z=0;z<nZonas;z++){
      int za=max(zonas[z].y0,ya),zb=min(zonas[z].y1,yb);
      int xa=max(zonas[z].x0,x0),xb=min(zonas[z].x1,x1);
      for(int fy=za;fy<=zb;fy++){
        int base=(fy-ya)*w-x0;
        for(int fx=xa;fx<=xb;fx++){
          linea[base+fx]=zonas[z].pal[buf[base+fx]];
        }
      }
    }
    tft.pushImage(x0,ya,w,hh,linea);
    mientrasDibuja();
  }
}

bool igual(const Inst &a,const Inst &b){
  return a.sp==b.sp&&a.cx==b.cx&&a.cy==b.cy&&a.sx==b.sx&&a.sy==b.sy&&
      a.alfa==b.alfa&&a.espejo==b.espejo&&a.version==b.version;
}

const int MAX_SUCIOS=48;
int DX0[MAX_SUCIOS],DY0[MAX_SUCIOS],DX1[MAX_SUCIOS],DY1[MAX_SUCIOS],nSucios=0;
bool todoSucio=true;

void marcar(int x0,int y0,int x1,int y1){
  if(nSucios>=MAX_SUCIOS){
    todoSucio=true;
    return;
  }
  DX0[nSucios]=x0;
  DY0[nSucios]=y0;
  DX1[nSucios]=x1;
  DY1[nSucios]=y1;
  nSucios++;
}

// rectangulos que cambiaron en el fondo (I) desde afuera, p. ej. el texto del modo juego
// se guardan aparte pq actPantalla empieza de cero cada vez
const int MAX_PEND=16;
int PX0p[MAX_PEND],PY0p[MAX_PEND],PX1p[MAX_PEND],PY1p[MAX_PEND],nPend=0;
void marcarFondo(int x0,int y0,int x1,int y1){
  if(nPend>=MAX_PEND){
    todoSucio=true;
    return;
  }
  PX0p[nPend]=max(0,x0);
  PY0p[nPend]=max(0,y0);
  PX1p[nPend]=min(ANCHO-1,x1);
  PY1p[nPend]=min(ALTO-1,y1);
  nPend++;
}

void actPantalla(){
  nSucios=0;
  for(int i=0;i<nPend;i++){
    marcar(PX0p[i],PY0p[i],PX1p[i],PY1p[i]);
  }
  nPend=0;
  for(int i=0;i<nInst;i++){
    bool ya=false;
    for(int j=0;j<nAntes&&!ya;j++){
      ya=igual(inst[i],antes[j]);
    }
    if(!ya){
      marcar(inst[i].x0,inst[i].y0,inst[i].x1,inst[i].y1);
    }
  }
  for(int j=0;j<nAntes;j++){
    bool sigue=false;
    for(int i=0;i<nInst&&!sigue;i++){
      sigue=igual(inst[i],antes[j]);
    }
    if(!sigue){
      marcar(antes[j].x0,antes[j].y0,antes[j].x1,antes[j].y1);
    }
  }
  if(todoSucio){
    nSucios=0;
    marcar(0,0,ANCHO-1,ALTO-1);
    todoSucio=false;
  }
  // jugando: la cara chiquita va en un solo rectangulo, si no un ojo se movia despues del otro
  if(jugando){
    int bx0=ANCHO,by0=ALTO,bx1=-1,by1=-1,n=0;
    for(int r=0;r<nSucios;r++){
      if(DX1[r]>=MINI_X&&DY1[r]>=MINI_Y){
        bx0=min(bx0,DX0[r]);
        by0=min(by0,DY0[r]);
        bx1=max(bx1,DX1[r]);
        by1=max(by1,DY1[r]);
      }
      else{
        DX0[n]=DX0[r];
        DY0[n]=DY0[r];
        DX1[n]=DX1[r];
        DY1[n]=DY1[r];
        n++;
      }
    }
    nSucios=n;
    if(bx1>=0){
      marcar(bx0,by0,bx1,by1);
    }
  }
  // juntar los que se enciman
  bool junto=true;
  while(junto){
    junto=false;
    for(int a=0;a<nSucios&&!junto;a++){
      for(int b=a+1;b<nSucios&&!junto;b++){
        if(DX0[a]<=DX1[b]+2&&DX0[b]<=DX1[a]+2&&DY0[a]<=DY1[b]+2&&DY0[b]<=DY1[a]+2){
          DX0[a]=min(DX0[a],DX0[b]);
          DY0[a]=min(DY0[a],DY0[b]);
          DX1[a]=max(DX1[a],DX1[b]);
          DY1[a]=max(DY1[a],DY1[b]);
          nSucios--;
          DX0[b]=DX0[nSucios];
          DY0[b]=DY0[nSucios];
          DX1[b]=DX1[nSucios];
          DY1[b]=DY1[nSucios];
          junto=true;
        }
      }
    }
  }
  for(int r=0;r<nSucios;r++){
    componer(DX0[r],DY0[r],DX1[r],DY1[r]);
  }
  nAntes=nInst;
  for(int i=0;i<nInst;i++){
    antes[i]=inst[i];
  }
}

// en jugando las esquinas se encogen igual que la cara (es lento pero solo pasa al cambiar de modo)
const int MINI_W=(int)(ANCHO*MINI)+1,MINI_H=(int)(ALTO*MINI)+1;
uint8_t miniPx[MINI_W*MINI_H];
void cargarFondo(bool mini){
  memset(I,0,sizeof(I));
  dibMarco();
  if(mini){
    Sprite fondo={&I[0][0],ANCHO,ALTO,0,0};
    const float paso=1/MINI;
    const int m=(int)ceilf(paso);
    for(int y=0;y<MINI_H;y++){
      for(int x=0;x<MINI_W;x++){
        float u0=(x+0.5f)*paso,v0=(y+0.5f)*paso,val=0;
        for(int j=0;j<m;j++){
          for(int i=0;i<m;i++){
            float v=bilineal(&fondo,u0+((i+0.5f)/m-0.5f)*paso,v0+((j+0.5f)/m-0.5f)*paso);
            if(v>val){
              val=v;
            }
          }
        }
        miniPx[y*MINI_W+x]=val;
      }
    }
    memset(I,0,sizeof(I));
    for(int y=0;y<MINI_H;y++){
      for(int x=0;x<MINI_W;x++){
        int X=(int)MINI_X+x,Y=(int)MINI_Y+y;
        if(X<ANCHO&&Y<ALTO){
          I[Y][X]=miniPx[y*MINI_W+x];
        }
      }
    }
  }
  dibBat();
}
