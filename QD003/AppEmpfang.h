#pragma once
#include "Steuerung.h"
#include <string.h>

// TCP kann ein Telegramm auf mehrere Lesevorgänge verteilen.
struct AppEmpfang {
 uint8_t daten[120]={};
 unsigned n=0;
 uint32_t letzte=0,aktiv=0;
 bool herz=false;
 bool byteIn(uint8_t b,uint32_t t){
   if(t-letzte>500)n=0;
   letzte=t;
   if(n<2){
     if(b==200){herz=true;aktiv=t;n=0;return false;}
     n=(n==1 && b==0x55)?2:(b==0xff?1:0);
     return false;
   }
   if(n==2){
     if(b<7 || b>sizeof(daten)-3){n=b==0xff?1:0;return false;}
     memset(daten,0,sizeof daten);
   }
   daten[n++]=b;
   if(n!=unsigned(daten[2])+3)return false;
   bool ok=appPaket(n,daten[9],daten[10]);
   n=0;
   if(ok)aktiv=t;
   return ok;
 }
 bool verloren(uint32_t t,bool manuell) const{
   return (herz || manuell) && t-aktiv>3000;
 }
};

// Die V2-Motorbibliothek setzt genau 40 Prozent intern auf null.
static inline int appTempo(int v){return v>=102 && v<=104?105:v;}
