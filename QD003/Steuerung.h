#pragma once
#include <stdint.h>
static inline bool appPaket(int n,int aktion,int geraet){
 if(n<10 || n>120)return false;
 if(aktion==3 || aktion==4 || aktion==5)return true;
 if(n<11 || (aktion!=1 && aktion!=2))return false;
 if(aktion==1 && (geraet==2 || geraet==3 || geraet==12 || geraet==13 || geraet==35 || (geraet>=41&&geraet<=43)))return n>=13;
 return true;
}
struct Klassisch {
 enum Weg {Halt,Gerade,Links,Rechts,BogenLinks,BogenRechts};
 uint32_t letzte=0;
 bool gesehen=false,gesperrt=false;
 Weg zuletzt=Halt;
 int regel(int m,bool drei,uint32_t jetzt){
  if((m&5)==5){gesperrt=true;return zuletzt=Halt;}
  if(!m){
   if(gesperrt)return Halt;
   if(drei){
    // Nur eine kurze Lücke überbrücken und keine neue Richtung erraten.
    if(!gesehen || jetzt-letzte>=85)return Halt;
    return zuletzt;
   }
   if(jetzt-letzte >= (gesehen?420u:700u))return Halt;
   if(gesehen && jetzt-letzte<85 && (zuletzt==Links||zuletzt==Rechts))return zuletzt;
   return Gerade;
  }
  letzte=jetzt;gesehen=true;gesperrt=false;
  if(m==6)return zuletzt=BogenLinks;
  if(m==3)return zuletzt=BogenRechts;
  if(m==4)return zuletzt=Links;
  if(m==1)return zuletzt=Rechts;
  return zuletzt=Gerade;
 }
};
struct Radpaar {int links,rechts;};
static inline Radpaar raeder(int weg,bool anfahren){
 switch(weg){
  case Klassisch::Gerade:return anfahren?Radpaar{210,210}:Radpaar{180,180};
  case Klassisch::Links:return {-190,190};
  case Klassisch::Rechts:return {190,-190};
  case Klassisch::BogenLinks:return {130,205};
  case Klassisch::BogenRechts:return {205,130};
  default:return {0,0};
 }
}
// Die Kamera meldet den Winkel nur bei neuen Messdaten.
struct Kameraspur {
 int kurs=0;
 uint32_t letzte=0;
 int regel(bool neu,int winkel,uint32_t jetzt){
  if(neu){
    letzte=jetzt;
    if(winkel< -50 || winkel>52)kurs=0;
    else if(winkel< -10 || (kurs==4 && winkel< -6))kurs=4;
    else if(winkel>15 || (kurs==3 && winkel>10))kurs=3;
    else kurs=1;
  }
  if(jetzt-letzte>=320)kurs=0;
  return kurs;
 }
};

// Vermeidet die mechanisch ungeprüften Endlagen, lässt die Mitte unverändert.
static inline int kameraWinkel(int grad){
 if(grad>=85 && grad<=95)return 90;
 return grad<30?30:grad>150?150:grad;
}
