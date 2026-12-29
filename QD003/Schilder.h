#pragma once
#include <stdint.h>
#include <string.h>
struct Schilder {
 enum Zeichen { LEER, VOR, LI, RE, WENDE, SPERRE };
 static Zeichen lesen(const char* text){
   char key[24]={};unsigned n=0;
   for(;*text;++text){
     char c=*text;
     if(c=='_'||c=='-'||c==' '||c=='\r'||c=='\n'||c=='\t')continue;
     if(n>=sizeof(key)-1)return LEER;
     key[n++]=(c>='A'&&c<='Z')?c+32:c;
   }
   if(!strcmp(key,"gostraight")||!strcmp(key,"straight"))return VOR;
   if(!strcmp(key,"turnleft")||!strcmp(key,"left"))return LI;
   if(!strcmp(key,"turnright")||!strcmp(key,"right"))return RE;
   if(!strcmp(key,"turnaround")||!strcmp(key,"uturn"))return WENDE;
   if(!strcmp(key,"throughout")||!strcmp(key,"stop")||!strcmp(key,"noentry"))return SPERRE;
   return LEER;
 }
 static const char* name(Zeichen z){
   const char* namen[]={"","Geradeaus","Links abbiegen","Rechts abbiegen","Wenden","Durchfahrt verboten"};
   return namen[z];
 }
 Zeichen kandidat=LEER, aktiv=LEER, gesperrt=LEER;
 uint32_t letzte=0, start=0, bestaetigt=0;
 void gesehen(Zeichen z,uint32_t t){
   if(z==LEER)return;
   if(z==SPERRE){aktiv=LEER;gesperrt=SPERRE;kandidat=LEER;letzte=t;return;}
   if(gesperrt==SPERRE)return;
   fahren(t);
   if(aktiv!=LEER){
     if(z==aktiv)bestaetigt=t;
     kandidat=LEER;return;
   }
   bool sicher=z==kandidat && t-letzte<=1050;
   kandidat=z;letzte=t;
   if(z==gesperrt){bestaetigt=t;return;}
   if(!sicher)return;
   aktiv=gesperrt=z;
   start=bestaetigt=t;
 }
 Zeichen fahren(uint32_t t){
   if(gesperrt==SPERRE)return LEER;
   if(aktiv!=LEER){
      uint32_t dauer=aktiv==VOR?1050u:aktiv==WENDE?1350u:480u;
      if(t-start>=dauer)aktiv=LEER;
   }
   if(aktiv==LEER && t-bestaetigt>2300)gesperrt=LEER;
   return aktiv;
 }
};
