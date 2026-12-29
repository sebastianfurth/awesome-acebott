#pragma once
#include "Fernbedienung.h"
namespace Fern {
constexpr int pin=4;
static portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
static volatile uint32_t zeiten[64];
static volatile uint8_t kopf=0,ende=0;
static volatile bool voll=false;
static Fernbedienung ir;
static Fernbedienung::Fahrt zuletzt=Fernbedienung::Halt;

static void IRAM_ATTR signal(){
  uint32_t jetzt=micros();
  portENTER_CRITICAL_ISR(&mux);
  uint8_t weiter=(kopf+1)&63;
  if(weiter==ende)voll=true;
  else{zeiten[kopf]=jetzt;kopf=weiter;}
  portEXIT_CRITICAL_ISR(&mux);
}
static void begin(){
  pinMode(pin,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pin),signal,FALLING);
  Serial.println("IR-Fernbedienung GPIO 4 bereit");
}
static void tick(bool sperre,bool probe){
  uint32_t puffer[64];int n=0;
  portENTER_CRITICAL(&mux);
  if(sperre || voll){
    ende=kopf;voll=false;sperre=true;
  }else while(ende!=kopf){
    puffer[n++]=zeiten[ende];ende=(ende+1)&63;
  }
  portEXIT_CRITICAL(&mux);
  if(sperre)ir=Fernbedienung();
  else{
    for(int i=0;i<n;++i)ir.puls(puffer[i]);
    ir.ablauf(micros());
  }
  if(ir.fahrt==zuletzt)return;
  zuletzt=ir.fahrt;
  const int befehl[]={Stop,Forward,Backward,Contrarotate,Clockwise,Move_Left,Move_Right};
  const char* text[]={"Stopp","Vorwärts","Rückwärts","Links drehen","Rechts drehen","Seitwärts links","Seitwärts rechts"};
  const int overlay[]={0,1,2,3,4,3,4};
  richtung=overlay[zuletzt];
  if(!probe || !zuletzt)Acebott.Move(befehl[zuletzt],zuletzt?190:0);
  Serial.printf("Fernbedienung %d%s\n",int(zuletzt),probe?" Test":"");
  melden(text[zuletzt]);
}
}
