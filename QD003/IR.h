#pragma once
#include "Spur.h"
#include <Preferences.h>
static Referenz ref, mess;
static Spur spur;
static Klassisch klassisch;
static bool kalibriert=false, weiss=false, diagnose=false;
static int ir[3], maske=0, letzterAntrieb=-1;
static uint32_t letzteMessung=0, letzteFahrt=0, letzterBericht=0;
static void ladeIR(){
 Preferences p;
 if(p.begin("qd003ir",true)){
   if(p.getBytesLength("v1")==sizeof(ref) && p.getBytes("v1",&ref,sizeof(ref))==sizeof(ref) && ref.gueltig())kalibriert=true;
   else ref=Referenz();
   p.end();
 }
 irKal=kalibriert;
}
static void liesIR(){
 const int pin[]={Left_Line,Center_Line,Right_Line};
 for(int i=0;i<3;i++){
   int a=analogRead(pin[i]),b=analogRead(pin[i]),c=analogRead(pin[i]);
   ir[i]=a+b+c-min(a,min(b,c))-max(a,max(b,c));
 }
 maske=ref.muster(ir,maske);
 irLinks=ir[0];irMitte=ir[1];irRechts=ir[2];irBits=maske;
}
static uint32_t weissZeit=0;
static int hellSpanne[3],dunkelSpanne[3];
static bool aufnahme(int* dest,int* spanne){
 int sum[3]={},lo[]={4095,4095,4095},hi[3]={};
 for(int k=0;k<32;k++){
  liesIR();
  for(int i=0;i<3;i++){sum[i]+=ir[i];lo[i]=min(lo[i],ir[i]);hi[i]=max(hi[i],ir[i]);}
  delay(6);
 }
 for(int i=0;i<3;i++){if(hi[i]-lo[i]>450)return false;spanne[i]=hi[i]-lo[i];dest[i]=sum[i]/32;}
 Serial.printf("Referenz %d %d %d\n",dest[0],dest[1],dest[2]);return true;
}
static void kalibriere(int taste){
 if(taste=='S'){
   Preferences p;
   kalStatus=5;
   if(p.begin("qd003ir",false)){
     if(!p.isKey("v1")||p.remove("v1")){
       ref=Referenz();maske=0;irKal=kalibriert=weiss=false;kalStatus=6;
     }
     p.end();
   }
   return;
 }
 if(taste=='H'){weiss=aufnahme(mess.hell,hellSpanne);weissZeit=millis();kalStatus=weiss?1:2;Serial.println(weiss?"Hell OK":"Hell instabil");}
 if(taste=='D'){
   if(!weiss || !aufnahme(mess.dunkel,dunkelSpanne) || !mess.stabil(hellSpanne,dunkelSpanne)){kalStatus=weiss?3:0;Serial.println("Kontrast zu gering oder instabil. Nicht gespeichert.");return;}
   kalStatus=5;Preferences p;
   if(p.begin("qd003ir",false)){
     if(p.putBytes("v1",&mess,sizeof(mess))==sizeof(mess)){
      kalStatus=4;maske=0;ref=mess;irKal=kalibriert=true;weiss=false;Serial.println("IR gespeichert");
     }
     p.end();
   }
 }
}
static void irTaste(int taste){
 if(taste=='I'){
   Acebott.Move(Stop,0);diagnose=true;weiss=false;
   Serial.println("IR-Diagnose aktiv. Fahrbefehle gesperrt bis Neustart.");
 }
 if(!diagnose)return;
 kalibriere(taste);
}
static void irMonitor(){
 if(weiss && millis()-weissZeit>90000){weiss=false;kalStatus=0;}
 if(millis()-letzteMessung>=30){liesIR();letzteMessung=millis();}
 if(diagnose && millis()-letzterBericht>=300){
   Serial.printf("IR %d %d %d | %d%d%d\n",ir[0],ir[1],ir[2],maske>>2,(maske>>1)&1,maske&1);letzterBericht=millis();
 }
}
static void irStart(bool kombi){
 klassisch=Klassisch();klassisch.letzte=millis();spur=Spur();spur.kombi=kombi && schilder.load();maske=0;letzterAntrieb=-1;
 irModus=spur.kombi?5:kombi?2:1;
 if(spur.kombi){if(!trocken)setNeigung(90);lichtStart=true;}
 acb_canmv.Default_menu();
 acb_canmv.rx.anz=0;
 melden(spur.kombi?"Spur und Schilder":kombi?"Spur zwei":"Spur eins");
}
static void irFahren(){
 if(millis()-letzteMessung<25)return;
 letzteMessung=millis();
 bool schildDa=spur.kombi && spur.phase!=Spur::ENDE && acb_canmv.Traffic_recognize(1);
 if(spur.kombi)reflexSchutz();
 if(schildDa){
    String tag=acb_canmv.getTag();tag.trim();
    auto z=Schilder::lesen(tag.c_str());
    const Spur::Schild code[]={Spur::KEINS,Spur::VOR,Spur::LI,Spur::RE,Spur::WENDE,Spur::SPERRE};
    if(z!=Schilder::LEER){
      spur.schild(code[z],millis());
      if(z==Schilder::SPERRE || spur.wahl==code[z])melden(Schilder::name(z));
    }
 }
 liesIR();
 int f=spur.kombi ? (int)spur.regel(maske,millis()) : klassisch.regel(maske,function_mode==TRACK_2,millis());
 if(spur.phase==Spur::ENDE)irModus=4;
 else if(spur.phase==Spur::WARTEN)irModus=3;
 else irModus=spur.kombi?5:(function_mode==TRACK_2?2:1);
 static uint32_t los=0;
 static bool impuls=false;
 uint32_t jetzt=millis();
 if(f && letzterAntrieb<=0)los=jetzt;
 bool start=!spur.kombi && f==Klassisch::Gerade && jetzt-los<135;
 if(f==letzterAntrieb && impuls==start && jetzt-letzteFahrt<150)return;
 impuls=start;letzterAntrieb=f;letzteFahrt=jetzt;
 richtung=(f==2||f==4)?3:(f==3||f==5)?4:f;
 Radpaar r=raeder(f,start);
 if(trocken){
  Serial.printf("IR Modus %d Muster %d Fahrt %d Soll %d/%d\n",(int)irModus.load(),maske,f,r.links,r.rechts);
  return;
 }
 if(f==Spur::HALT)Acebott.Move(Stop,0);
 else if(spur.kombi){
   if(f==Spur::GERADE)Acebott.Move(Forward,145);
   else Acebott.Move(f==Spur::LINKS?Contrarotate:Clockwise,155);
 }else{
   Acebott.motorControl(1,r.links);Acebott.motorControl(2,r.links);
   Acebott.motorControl(3,r.rechts);Acebott.motorControl(4,r.rechts);
 }
}
