#pragma once
#include <stdint.h>

// QD001 V2, Lektion 4.2.1. Zeitabstand fallender Flanken in Mikrosekunden.
// Keine Timer für Servo, Ton oder die serielle Verbindung belegen.
struct Fernbedienung {
 enum Fahrt { Halt, Vor, Zurueck, Links, Rechts, SeitLinks, SeitRechts };
 Fahrt taste=Halt, fahrt=Halt;
 uint32_t flanke=0, empfang=0, daten=0;
 uint8_t bits=0;
 bool start=false, lesen=false;
 static Fahrt richtung(uint32_t wort){
   switch(wort){
    case 0xB946FF00u:return Vor;
    case 0xEA15FF00u:return Zurueck;
    case 0xBB44FF00u:return Links;
    case 0xBC43FF00u:return Rechts;
    case 0xE916FF00u:return SeitLinks;
    case 0xF20DFF00u:return SeitRechts;
    default:return Halt;
   }
 }
 void ablauf(uint32_t t){
   if(t-empfang>=190000u)fahrt=taste=Halt;
 }
 void puls(uint32_t t){
   ablauf(t);
   uint32_t dt=t-flanke;
   flanke=t;
   if(dt>=20000){if(lesen)fahrt=taste=Halt;start=true;lesen=false;return;}
   if(start){
     start=false;
     if(dt>=12400 && dt<=14600){
       daten=0;bits=0;lesen=true;
     }else if(dt>=10200 && dt<=12100 && taste!=Halt && t-empfang>=35000){
       fahrt=taste;empfang=t;
     }
     return;
   }
   if(!lesen)return;
   if(dt>=1780 && dt<=2750)daten|=uint32_t(1)<<bits;
   else if(dt<780 || dt>1480){lesen=false;fahrt=taste=Halt;return;}
   if(++bits<32)return;
   lesen=false;
   Fahrt neu=richtung(daten);
   // Erst ein Repeat oder ein zweites identisches Volltelegramm startet die Fahrt.
   fahrt=neu==taste?neu:Halt;
   taste=neu;empfang=t;
 }
};
