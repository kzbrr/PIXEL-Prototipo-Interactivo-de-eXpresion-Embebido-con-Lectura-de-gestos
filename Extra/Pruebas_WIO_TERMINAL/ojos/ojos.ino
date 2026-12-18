#include "TFT_eSPI.h"

TFT_eSPI tft;
TFT_eSprite sprite=TFT_eSprite(&tft);

float miradaX=0;
float miradaY=0;
float objetivoX=0;
float objetivoY=0;

unsigned long ultimoCambio=0;
unsigned long siguienteCambio=0;
unsigned long inicioExpresion=0;
unsigned long ultimoClick=0;

int expresion=0;//0 normal 1 feliz 2 parpadeo
int modoJoystick=0;//0 auto 1 joystick
int colores=0;
int diseno=0;//0 normal 1 rotomdex 2 gatito pixel

bool comp=false;
bool compDiseno=false;

uint16_t colorOjos=TFT_BLUE;

int coloresRotom=0;//0 rojo original 1 azul 2 verde
uint16_t rojoRotom;
uint16_t rojoOscuroRotom;

int coloresGato=0;//0 rosa 1 azul 2 verde
uint16_t gatoP;//color principal
uint16_t gatoM;//color medio
uint16_t gatoO;//color oscuro

void aplicarColorGato(){

  switch(coloresGato){

    case 0:
      gatoP=sprite.color565(240,110,150);
      gatoM=sprite.color565(200,80,120);
      gatoO=sprite.color565(110,45,70);
      break;

    case 1:
      gatoP=sprite.color565(80,170,255);
      gatoM=sprite.color565(55,130,210);
      gatoO=sprite.color565(30,70,120);
      break;

    case 2:
      gatoP=sprite.color565(90,220,120);
      gatoM=sprite.color565(60,170,90);
      gatoO=sprite.color565(30,100,50);
      break;
  }
}

void cambiarColor(uint16_t &colorOjos){

  if(digitalRead(WIO_KEY_B)==LOW && comp==false){

    if(diseno==1){

      coloresRotom+=1;

      if(coloresRotom>2){
        coloresRotom=0;
      }

      switch(coloresRotom){

        case 0:
          rojoRotom=sprite.color565(232,74,71);
          rojoOscuroRotom=sprite.color565(176,38,44);
          break;

        case 1:
          rojoRotom=sprite.color565(60,140,230);
          rojoOscuroRotom=sprite.color565(30,90,170);
          break;

        case 2:
          rojoRotom=sprite.color565(60,170,80);
          rojoOscuroRotom=sprite.color565(30,110,50);
          break;
      }
    }

    else if(diseno==2){

      coloresGato+=1;

      if(coloresGato>2){
        coloresGato=0;
      }

      aplicarColorGato();
    }

    else{

      colores+=1;

      switch(colores){

        case 1:
          colorOjos=TFT_BLUE;
          break;

        case 2:
          colorOjos=TFT_RED;
          break;

        case 3:
          colorOjos=TFT_GREEN;
          break;
      }

      if(colores>2){
        colores=0;
      }
    }

    comp=true;
  }

  if(digitalRead(WIO_KEY_B)==HIGH){
    comp=false;
  }
}

void cambiarDiseno(){

  if(digitalRead(WIO_KEY_C)==LOW && compDiseno==false){

    diseno+=1;

    if(diseno>2){
      diseno=0;
    }

    compDiseno=true;
  }

  if(digitalRead(WIO_KEY_C)==HIGH){
    compDiseno=false;
  }
}

void dibujarOjoNormal(int cx,int cy,float miradaX,float miradaY,bool feliz,bool cerrado,uint16_t color){

  if(cerrado){
    sprite.drawLine(cx-34,cy,cx-23,cy+4,color);
    sprite.drawLine(cx-23,cy+4,cx-11,cy+6,color);
    sprite.drawLine(cx-11,cy+6,cx,cy+7,color);
    sprite.drawLine(cx,cy+7,cx+11,cy+6,color);
    sprite.drawLine(cx+11,cy+6,cx+23,cy+4,color);
    sprite.drawLine(cx+23,cy+4,cx+34,cy,color);
    return;
  }

  if(feliz){
    sprite.drawLine(cx-34,cy+6,cx-24,cy-3,color);
    sprite.drawLine(cx-24,cy-3,cx-12,cy-8,color);
    sprite.drawLine(cx-12,cy-8,cx,cy-10,color);
    sprite.drawLine(cx,cy-10,cx+12,cy-8,color);
    sprite.drawLine(cx+12,cy-8,cx+24,cy-3,color);
    sprite.drawLine(cx+24,cy-3,cx+34,cy+6,color);
    return;
  }

  sprite.fillEllipse(cx,cy,42,48,color);

  float movimientoX=miradaX*0.67;
  float movimientoY=miradaY*0.75;

  if(movimientoX>8){
    movimientoX=8;
  }

  if(movimientoX<-8){
    movimientoX=-8;
  }

  if(movimientoY>6){
    movimientoY=6;
  }

  if(movimientoY<-6){
    movimientoY=-6;
  }

  float pupilaX=cx+movimientoX;
  float pupilaY=cy+movimientoY;

  sprite.fillEllipse(pupilaX,pupilaY,25,32,TFT_BLACK);
  sprite.fillCircle(pupilaX-8,pupilaY-12,5,TFT_WHITE);
}

void dibujarBocaNormal(){

  sprite.drawLine(137,188,145,194,TFT_WHITE);
  sprite.drawLine(145,194,153,197,TFT_WHITE);
  sprite.drawLine(153,197,160,198,TFT_WHITE);
  sprite.drawLine(160,198,167,197,TFT_WHITE);
  sprite.drawLine(167,197,175,194,TFT_WHITE);
  sprite.drawLine(175,194,183,188,TFT_WHITE);
}

void dibujarCaraNormal(){

  sprite.fillSprite(TFT_BLACK);

  bool feliz=false;
  bool cerrado=false;

  if(expresion==1){
    feliz=true;
  }

  if(expresion==2){
    cerrado=true;
  }

  dibujarOjoNormal(71,116,miradaX,miradaY,feliz,cerrado,colorOjos);
  dibujarOjoNormal(249,116,miradaX,miradaY,feliz,cerrado,colorOjos);

  dibujarBocaNormal();
}

void elipseInclinada(float cx,float cy,float a,float b,float s,uint16_t color){

  float c=sqrtf(1-s*s);
  float A=c*c/(a*a)+s*s/(b*b);
  float D=s*s/(a*a)+c*c/(b*b);
  float E=2*c*s*(1/(a*a)-1/(b*b));
  int ext=(int)ceilf(sqrtf(a*a*s*s+b*b*c*c));

  for(int y=(int)cy-ext;y<=(int)cy+ext;y++){

    float dy=y-cy;
    float B=E*dy;
    float C=D*dy*dy-1;
    float disc=B*B-4*A*C;

    if(disc>=0){
      float raiz=sqrtf(disc);
      int x1=(int)ceilf(cx+(-B-raiz)/(2*A));
      int x2=(int)floorf(cx+(-B+raiz)/(2*A));

      if(x2>=x1){
        sprite.drawFastHLine(x1,y,x2-x1+1,color);
      }
    }
  }
}

void circuloCortado(int cx,int cy,int r,int yMin,uint16_t color){

  for(int y=yMin;y<=cy+r;y++){

    float dy=y-cy;
    int dx=(int)sqrtf(r*r-dy*dy);

    sprite.drawFastHLine(cx-dx,y,2*dx+1,color);
  }
}

void parpadoRotom(int cx,int cy,float s,bool feliz){

  uint16_t azul=colorOjos;

  if(colorOjos==TFT_BLUE){
    azul=sprite.color565(0,120,200);
  }

  float c=sqrtf(1-s*s);
  int px[7];
  int py[7];

  for(int i=0;i<7;i++){

    float t=(i-3)/3.0;
    float x=t*28;
    float y;

    if(feliz){
      y=-(1-t*t)*13+5;
    }

    else{
      y=(1-t*t)*6-1;
    }

    px[i]=(int)(cx+x*c-y*s);
    py[i]=(int)(cy+x*s+y*c);
  }

  for(int d=-1;d<=1;d++){

    for(int i=0;i<6;i++){
      sprite.drawLine(px[i],py[i]+d,px[i+1],py[i+1]+d,azul);
    }
  }
}

void dibujarOjoRotom(int cx,int cy,float miradaX,float miradaY,bool feliz,bool cerrado,float s){

  uint16_t azul=colorOjos;

  if(colorOjos==TFT_BLUE){
    azul=sprite.color565(0,120,200);
  }

  float c=sqrtf(1-s*s);

  elipseInclinada(cx,cy,33,49,s,rojoOscuroRotom);
  elipseInclinada(cx,cy,30,46,s,azul);
  elipseInclinada(cx,cy,28,44,s,TFT_WHITE);

  if(cerrado){
    parpadoRotom(cx,cy,s,false);
    return;
  }

  if(feliz){
    parpadoRotom(cx,cy,s,true);
    return;
  }

  float dx=miradaX*0.4;
  float dy=miradaY*0.5;

  float lx=dx*c+dy*s;
  float ly=-dx*s+dy*c;

  if(lx>5){
    lx=5;
  }

  if(lx<-5){
    lx=-5;
  }

  if(ly>4){
    ly=4;
  }

  if(ly<-4){
    ly=-4;
  }

  float pupilaX=cx+lx*c-ly*s;
  float pupilaY=cy+lx*s+ly*c;

  elipseInclinada(pupilaX,pupilaY,19,34,s,azul);

  float lado=-1;

  if(s<0){
    lado=1;
  }

  for(int i=0;i<2;i++){

    float signo=lado;
    float v=-2;

    if(i==1){
      signo=-lado;
      v=4;
    }

    float ax=cx+signo*12*c-v*s;
    float ay=cy+signo*12*s+v*c;
    float bx=cx+signo*28*c-v*s;
    float by=cy+signo*28*s+v*c;

    sprite.drawLine(ax,ay,bx,by,azul);
    sprite.drawLine(ax,ay+1,bx,by+1,azul);
  }
}

void dibujarBocaRotom(){

  uint16_t azul=sprite.color565(15,100,180);
  int ytAnterior=108;
  int ybAnterior=108;

  for(int x=126;x<=194;x++){

    float t=(x-126)/68.0;
    float u=2*t-1;
    int yt=(int)(108-4*t+5*(1-u*u));
    int yb=(int)(yt+22*(1-u*u));

    sprite.drawFastVLine(x,yt,yb-yt+1,TFT_WHITE);

    if(x>126){
      sprite.drawLine(x-1,ytAnterior,x,yt,azul);
      sprite.drawLine(x-1,ytAnterior+1,x,yt+1,azul);
      sprite.drawLine(x-1,ybAnterior,x,yb,azul);
      sprite.drawLine(x-1,ybAnterior+1,x,yb+1,azul);
    }

    ytAnterior=yt;
    ybAnterior=yb;
  }

  int dientes[2]={148,171};

  for(int i=0;i<2;i++){

    float t=(dientes[i]-126)/68.0;
    float u=2*t-1;
    int yt=(int)(108-4*t+5*(1-u*u));
    int yb=(int)(yt+22*(1-u*u));

    sprite.drawFastVLine(dientes[i],yt,yb-yt+1,azul);
    sprite.drawFastVLine(dientes[i]+1,yt,yb-yt+1,azul);
  }
}

void dibujarCaraRotom(){

  uint16_t rojo=rojoRotom;
  uint16_t rojoOscuro=rojoOscuroRotom;
  uint16_t gris=sprite.color565(58,50,52);
  uint16_t celeste=sprite.color565(125,211,248);

  sprite.fillSprite(rojo);

  sprite.fillCircle(10,43,7,rojoOscuro);
  sprite.fillCircle(10,43,5,gris);
  sprite.fillCircle(10,71,7,rojoOscuro);
  sprite.fillCircle(10,71,5,gris);
  sprite.fillCircle(310,43,7,rojoOscuro);
  sprite.fillCircle(310,43,5,gris);
  sprite.fillCircle(310,71,7,rojoOscuro);
  sprite.fillCircle(310,71,5,gris);

  sprite.fillEllipse(160,63,37,34,rojoOscuro);

  sprite.fillRoundRect(46,88,228,131,10,rojoOscuro);
  sprite.fillRoundRect(49,91,222,125,8,TFT_WHITE);

  sprite.fillTriangle(176,135,201,135,257,215,celeste);
  sprite.fillTriangle(176,135,257,215,232,215,celeste);
  circuloCortado(160,97,81,82,celeste);

  sprite.fillEllipse(160,63,34,31,gris);

  bool feliz=false;
  bool cerrado=false;

  if(expresion==1){
    feliz=true;
  }

  if(expresion==2){
    cerrado=true;
  }

  dibujarOjoRotom(100,62,miradaX,miradaY,feliz,cerrado,-0.342);
  dibujarOjoRotom(220,62,miradaX,miradaY,feliz,cerrado,0.342);

  dibujarBocaRotom();
}

//---------- GATITO PIXEL (cuadricula de 40x30 bloques de 8px) ----------

const char* orejaIzq[8]={
  "#.......",
  "##......",
  "#o#.....",
  "#oo#....",
  "#ooo#...",
  "#oooo#..",
  "#ooooo#.",
  "########"
};

const char* orejaDer[8]={
  ".......#",
  "......##",
  ".....#o#",
  "....#oo#",
  "...#ooo#",
  "..#oooo#",
  ".#ooooo#",
  "########"
};

const char* ojoAro[11]={
  "...#####...",
  "..#######..",
  ".#########.",
  "###########",
  "###########",
  "###########",
  "###########",
  "###########",
  ".#########.",
  "..#######..",
  "...#####..."
};

const char* ojoBlanco[9]={
  "..#####..",
  ".#######.",
  "#########",
  "#########",
  "#########",
  "#########",
  "#########",
  ".#######.",
  "..#####.."
};

const char* ojoPupila[7]={
  ".###.",
  "#oo##",
  "#oo##",
  "#####",
  "#####",
  "#####",
  ".###."
};

const char* ojoFeliz[5]={
  "...#####...",
  "..#######..",
  ".###...###.",
  "###.....###",
  "##.......##"
};

const char* ojoCerrado[3]={
  "##.......##",
  ".##.....##.",
  "..#######.."
};

const char* narizGato[2]={
  "####",
  ".##."
};

const char* bocaGato[2]={
  "#..##..#",
  ".##..##."
};

void bloque(int gx,int gy,uint16_t color){
  sprite.fillRect(gx*8,gy*8,8,8,color);
}

void rectBloque(int gx,int gy,int w,int h,uint16_t color){
  sprite.fillRect(gx*8,gy*8,w*8,h*8,color);
}

//'#' se dibuja con cP y 'o' con cO
void patron(int gx,int gy,const char* const filas[],int n,uint16_t cP,uint16_t cO){

  for(int y=0;y<n;y++){

    int ancho=strlen(filas[y]);

    for(int x=0;x<ancho;x++){

      char ch=filas[y][x];

      if(ch=='#'){
        bloque(gx+x,gy+y,cP);
      }

      else if(ch=='o'){
        bloque(gx+x,gy+y,cO);
      }
    }
  }
}

void dibujarOjoGato(int gx,int gy,bool feliz,bool cerrado){

  uint16_t pupila=sprite.color565(40,30,80);

  if(cerrado){
    patron(gx,gy+5,ojoCerrado,3,gatoP,gatoP);
    return;
  }

  if(feliz){
    patron(gx,gy+2,ojoFeliz,5,gatoP,gatoP);
    return;
  }

  patron(gx,gy,ojoAro,11,gatoP,gatoP);
  patron(gx+1,gy+1,ojoBlanco,9,TFT_WHITE,TFT_WHITE);

  int mx=0;
  int my=0;

  if(miradaX>4){
    mx=1;
  }

  if(miradaX<-4){
    mx=-1;
  }

  if(miradaY>3){
    my=1;
  }

  if(miradaY<-3){
    my=-1;
  }

  patron(gx+3+mx,gy+2+my,ojoPupila,7,pupila,TFT_WHITE);
}

void dibujarCaraGato(){

  uint16_t fondo=sprite.color565(12,6,18);
  uint16_t cuadricula=sprite.color565(26,14,32);

  sprite.fillSprite(fondo);

  for(int x=0;x<=320;x+=8){
    sprite.drawFastVLine(x,0,240,cuadricula);
  }

  for(int y=0;y<=240;y+=8){
    sprite.drawFastHLine(0,y,320,cuadricula);
  }

  //orejas
  patron(2,2,orejaIzq,8,gatoP,gatoO);
  patron(30,2,orejaDer,8,gatoP,gatoO);

  bool feliz=false;
  bool cerrado=false;

  if(expresion==1){
    feliz=true;
  }

  if(expresion==2){
    cerrado=true;
  }

  //ojos
  dibujarOjoGato(6,11,feliz,cerrado);
  dibujarOjoGato(23,11,feliz,cerrado);

  //nariz y boca
  patron(18,23,narizGato,2,gatoP,gatoP);
  patron(16,25,bocaGato,2,gatoP,gatoP);

  //mejillas
  rectBloque(8,23,2,2,gatoM);
  rectBloque(30,23,2,2,gatoM);

  //bigotes
  rectBloque(2,22,3,1,gatoM);
  rectBloque(2,25,3,1,gatoM);
  rectBloque(35,22,3,1,gatoM);
  rectBloque(35,25,3,1,gatoM);
}

void dibujarOjos(){

  if(diseno==0){
    dibujarCaraNormal();
  }

  else if(diseno==1){
    dibujarCaraRotom();
  }

  else if(diseno==2){
    dibujarCaraGato();
  }

  sprite.pushSprite(0,0);
}

void nuevaMirada(){

  int direccion=random(0,5);

  switch(direccion){

    case 0:
      objetivoX=-12;
      objetivoY=0;
      break;

    case 1:
      objetivoX=12;
      objetivoY=0;
      break;

    case 2:
      objetivoX=0;
      objetivoY=-8;
      break;

    case 3:
      objetivoX=0;
      objetivoY=8;
      break;

    case 4:
      objetivoX=0;
      objetivoY=0;
      break;
  }

  siguienteCambio=random(1000,2500);
  ultimoCambio=millis();
}

void leerBotonA(){

  if(digitalRead(WIO_KEY_A)==LOW){

    if(millis()-ultimoClick>300){

      modoJoystick=!modoJoystick;

      ultimoClick=millis();

      if(modoJoystick==1){
        objetivoX=0;
        objetivoY=0;
      }
    }
  }
}

void controlarJoystick(){

  if(digitalRead(WIO_5S_LEFT)==LOW){
    objetivoX=-12;
    objetivoY=0;
  }

  else if(digitalRead(WIO_5S_RIGHT)==LOW){
    objetivoX=12;
    objetivoY=0;
  }

  else if(digitalRead(WIO_5S_UP)==LOW){
    objetivoX=0;
    objetivoY=-8;
  }

  else if(digitalRead(WIO_5S_DOWN)==LOW){
    objetivoX=0;
    objetivoY=8;
  }

  else{
    objetivoX=0;
    objetivoY=0;
  }
}

void actualizarParpadeo(unsigned long ahora){

  unsigned long tiempo=ahora-inicioExpresion;

  if(tiempo>=random(120,220)){
    expresion=0;
  }
}

void setup(){

  randomSeed(micros());
  tft.begin();
  tft.setRotation(3);
  sprite.createSprite(320,240);

  rojoRotom=sprite.color565(232,74,71);
  rojoOscuroRotom=sprite.color565(176,38,44);

  aplicarColorGato();

  pinMode(WIO_KEY_A,INPUT_PULLUP);
  pinMode(WIO_KEY_B,INPUT_PULLUP);
  pinMode(WIO_KEY_C,INPUT_PULLUP);

  pinMode(WIO_5S_UP,INPUT_PULLUP);
  pinMode(WIO_5S_DOWN,INPUT_PULLUP);
  pinMode(WIO_5S_LEFT,INPUT_PULLUP);
  pinMode(WIO_5S_RIGHT,INPUT_PULLUP);
  pinMode(WIO_5S_PRESS,INPUT_PULLUP);

  miradaX=0;
  miradaY=0;

  nuevaMirada();
}

void loop(){

  unsigned long ahora=millis();

  leerBotonA();
  cambiarColor(colorOjos);
  cambiarDiseno();

  if(modoJoystick==0){

    miradaX+=(objetivoX-miradaX)*0.08;
    miradaY+=(objetivoY-miradaY)*0.08;

    if(ahora-ultimoCambio>=siguienteCambio){

      nuevaMirada();

      if(random(0,5)==0){
        expresion=1;
        inicioExpresion=ahora;
      }

      else if(random(0,3)==0){
        expresion=2;
        inicioExpresion=ahora;
      }

      else{
        expresion=0;
      }
    }

    if(expresion==1 && ahora-inicioExpresion>=1000){
      expresion=0;
    }

    if(expresion==2){
      actualizarParpadeo(ahora);
    }
  }

  else{

    controlarJoystick();
    expresion=0;

    miradaX+=(objetivoX-miradaX)*0.12;
    miradaY+=(objetivoY-miradaY)*0.12;
  }

  dibujarOjos();
}