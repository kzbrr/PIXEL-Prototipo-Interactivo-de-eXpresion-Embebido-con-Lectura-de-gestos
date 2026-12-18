// letras del modo juego, mismo estilo q el letrero de arriba (PX-04 | JUGANDO)
// trazos parejos con puntas redondas, todo en mayusculas
// cada letra va en una cuadricula de 4x6 (coordenadas x10)
// [cuantos puntos][x,y][x,y]... por trazo y un 0 al final de la letra
// si falta una letra se agrega abajo
#pragma once

const int8_t TRAZOS[]={
  2,20,0,20,42,2,20,60,20,60,0,2,20,54,13,70,0,2,8,30,32,30,0,2,20,60,20,60,0,9,10,0,30,0,40,10,40,50,30,60,10,60,0,50,0,10,10,0,0,3,8,12,20,0,20,60,0,7,0,10,10,0,30,0,40,10,40,20,0,60,40,60,0,7,0,10,10,0,30,0,40,10,40,20,30,30,15,30,6,30,30,40,40,40,50,30,60,10,60,0,50,0,4,30,60,30,0,0,40,40,40,0,8,40,0,0,0,0,30,30,30,40,40,40,50,30,60,0,60,0,11,40,10,30,0,10,0,0,10,0,50,10,60,30,60,40,50,40,40,30,30,0,30,0,3,0,0,40,0,15,60,0,16,10,30,0,20,0,10,10,0,30,0,40,10,40,20,30,30,10,30,0,40,0,50,10,60,30,60,40,50,40,40,30,30,0,11,40,30,10,30,0,20,0,10,10,0,30,0,40,10,40,50,30,60,10,60,0,50,0,2,20,18,20,18,2,20,50,20,50,0,7,0,10,10,0,30,0,40,10,40,20,20,36,20,43,2,20,60,20,60,0,6,0,60,0,10,10,0,30,0,40,10,40,60,2,0,35,40,35,0,6,0,0,30,0,40,10,40,20,30,30,0,30,6,30,30,40,40,40,50,30,60,0,60,0,0,0,8,40,10,30,0,10,0,0,10,0,50,10,60,30,60,40,50,0,7,0,0,30,0,40,10,40,50,30,60,0,60,0,0,0,4,40,0,0,0,0,60,40,60,2,0,30,30,30,0,3,40,0,0,0,0,60,2,0,30,30,30,0,10,40,10,30,0,10,0,0,10,0,50,10,60,30,60,40,50,40,30,20,30,0,2,0,0,0,60,2,40,0,40,60,2,0,30,40,30,0,2,10,0,30,0,2,20,0,20,60,2,10,60,30,60,0,5,40,0,40,50,30,60,10,60,0,50,0,2,0,0,0,60,2,40,0,6,34,2,16,26,40,60,0,3,0,0,0,60,40,60,0,5,0,60,0,0,20,30,40,0,40,60,0,4,0,60,0,0,40,60,40,0,0,9,10,0,30,0,40,10,40,50,30,60,10,60,0,50,0,10,10,0,0,7,0,60,0,0,30,0,40,10,40,20,30,30,0,30,0,9,10,0,30,0,40,10,40,50,30,60,10,60,0,50,0,10,10,0,2,26,46,42,62,0,7,0,60,0,0,30,0,40,10,40,20,30,30,0,30,2,20,30,40,60,0,12,40,10,30,0,10,0,0,10,0,20,10,30,30,30,40,40,40,50,30,60,10,60,0,50,0,2,0,0,40,0,2,20,0,20,60,0,6,0,0,0,50,10,60,30,60,40,50,40,0,0,3,0,0,20,60,40,0,0,5,0,0,0,60,20,30,40,60,40,0,0,2,0,0,40,60,2,40,0,0,60,0,3,0,0,20,30,40,0,2,20,30,20,60,0,4,0,0,40,0,0,60,40,60,0,2,20,-6,20,66,0
};

// donde empieza cada letra en TRAZOS, -1 si no existe (queda el espacio)
int inicioLetra(char c){
  switch(c){
    case '!': return 0;
    case ',': return 11;
    case '-': return 17;
    case '.': return 23;
    case '0': return 29;
    case '1': return 49;
    case '2': return 57;
    case '3': return 73;
    case '4': return 102;
    case '5': return 112;
    case '6': return 130;
    case '7': return 154;
    case '8': return 162;
    case '9': return 196;
    case ':': return 220;
    case '?': return 231;
    case 'A': return 252;
    case 'B': return 271;
    case 'C': return 298;
    case 'D': return 316;
    case 'E': return 332;
    case 'F': return 347;
    case 'G': return 360;
    case 'H': return 382;
    case 'I': return 398;
    case 'J': return 414;
    case 'K': return 426;
    case 'L': return 442;
    case 'M': return 450;
    case 'N': return 462;
    case 'O': return 472;
    case 'P': return 492;
    case 'Q': return 508;
    case 'R': return 533;
    case 'S': return 554;
    case 'T': return 580;
    case 'U': return 591;
    case 'V': return 605;
    case 'W': return 613;
    case 'X': return 625;
    case 'Y': return 636;
    case 'Z': return 649;
    case '|': return 659;
    default: return -1;
  }
}

const float AVANCE=5.0f;// ancho de letra mas separacion

// letra con su esquina de arriba a la izq en (x,y), s son pixeles x unidad (alto 6*s)
void letra(char c,float x,float y,float s,float nivel){
  if(c>='a'&&c<='z'){
    c=c-'a'+'A';
  }
  int i=inicioLetra(c);
  if(i<0){
    return;// espacio o letra q no existe
  }
  float r=max(1.0f,0.55f*s);// medio grosor
  while(TRAZOS[i]!=0){
    int n=TRAZOS[i++];
    float ax=x+TRAZOS[i]*s/10,ay=y+TRAZOS[i+1]*s/10;
    if(n==1){
      capsula(ax,ay,ax,ay,r*1.15f,nivel);// puntito
    }
    for(int k=1;k<n;k++){
      float bx=x+TRAZOS[i+2*k]*s/10,by=y+TRAZOS[i+2*k+1]*s/10;
      capsula(ax,ay,bx,by,r,nivel);
      ax=bx;
      ay=by;
    }
    i+=2*n;
  }
}

float anchoTexto(const char *t,int n,float s){
  return n>0?(n*AVANCE-1.0f)*s:0;
}

