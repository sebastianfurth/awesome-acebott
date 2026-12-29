#pragma once
#include <stdint.h>
struct Ziel {
 enum Kurs { RUHE, VOR, ZURUECK, LINKS, RECHTS };
 int x=0,h=0,anzahl=0;
 uint32_t letzte=0;
 Kurs kurs=RUHE;
 Kurs bild(int links,int breite,int hoehe,uint32_t jetzt){
  if(links<0||breite<5||links+breite>320||hoehe<5||hoehe>240)return pruefe(jetzt);
  int m=links+breite/2;
  // Kleine Reflexe sollen keine Fahrt starten. Ein sich entfernendes Ziel darf schrumpfen.
  if((anzahl<2 || jetzt-letzte>320 || m-x>100 || x-m>100) && (breite<32 || hoehe<32)){
    anzahl=0;return kurs=RUHE;
  }
  if(!anzahl || jetzt-letzte>320 || m-x>100 || x-m>100){
    x=m;h=hoehe;anzahl=1;letzte=jetzt;return kurs=RUHE;
  }
  letzte=jetzt;anzahl=2;
  x=(x+2*m+1)/3; h=(h+2*hoehe+1)/3;
  if(h>118 || (kurs==ZURUECK && h>108))return kurs=ZURUECK;
  if(x<85 || (kurs==LINKS && x<110))return kurs=LINKS;
  if(x>235 || (kurs==RECHTS && x>210))return kurs=RECHTS;
  if(h<95 || (kurs==VOR && h<101))return kurs=VOR;
  return kurs=RUHE;
 }
 uint32_t start=0;
 int leistung(Kurs vorher,uint32_t jetzt){
   if(kurs==RUHE)return 0;
   if(vorher==RUHE)start=jetzt;
   if(jetzt-start<170)return 225;
   return kurs==VOR?(h<55?205:h<80?195:185):185;
 }
 int lenkung()const{
   int e=x-160;
   if(e>-20 && e<20)return 0;
   return e>50?18:e< -50?-18:e/3;
 }
 Kurs pruefe(uint32_t jetzt){
   if(jetzt-letzte>320){anzahl=0;kurs=RUHE;}
   return kurs;
 }
};
