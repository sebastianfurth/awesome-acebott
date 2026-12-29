#pragma once
#include <stdint.h>
struct Referenz {
  // Weißpegel auf dem Blatt, volle Aussteuerung auf dem schwarzen Streifen.
  int hell[3]={115,185,95}, dunkel[3]={4095,4095,4095};
  bool gueltig() const {
    for(int i=0;i<3;i++){
      int d=dunkel[i]-hell[i];
      if((d>-180 && d<180) || hell[i]<0 || dunkel[i]<0 || hell[i]>4095 || dunkel[i]>4095) return false;
    }
    return true;
  }
  bool stabil(const int* hellRauschen,const int* dunkelRauschen) const{
    if(!gueltig())return false;
    for(int i=0;i<3;i++){
      int d=dunkel[i]-hell[i];
      if(d<3*hellRauschen[i] || d<3*dunkelRauschen[i])return false;
    }
    return true;
  }
  int muster(const int* v,int alt) const{
    int m=0;
    for(int i=0;i<3;i++){
      int bit=4>>i, d=dunkel[i]-hell[i];
      int schalt=hell[i]+d*((alt&bit)?44:56)/100;
      if(d>0?v[i]>=schalt:v[i]<=schalt)m|=bit;
    }
    return m;
  }
};
struct Spur {
  enum Fahrt { HALT, GERADE, LINKS, RECHTS };
  enum Phase { FOLGEN, WARTEN, VORZIEHEN, DREHEN, QUEREN, ENDE };
  enum Schild { KEINS, VOR, LI, RE, WENDE, SPERRE };
  Phase phase=FOLGEN;
  Schild wahl=KEINS, letzter=KEINS;
  uint32_t zeit=0, gesehen=0, start=0;
  bool kombi=false, verlassen=false;
  int treffer=0, mitte=0;
  void schild(Schild s,uint32_t jetzt){
    if(!kombi||s==KEINS)return;
    if(s==SPERRE){phase=ENDE;return;}
    if(phase!=FOLGEN && phase!=WARTEN)return;
    if(wahl!=s)wahl=KEINS;
    treffer=letzter==s && jetzt-gesehen<=1050?treffer+1:1;
    letzter=s; gesehen=jetzt;
    if(treffer>=2){wahl=s;zeit=jetzt;}
  }
  Fahrt halt(){ phase=ENDE; return HALT; }
  Fahrt regel(int m,uint32_t jetzt){
    if(phase==ENDE)return HALT;
    if(phase==FOLGEN){
      if(m==0 || m==5)return HALT;
      if(m==7){
        if(!kombi)return halt();
        phase=WARTEN;start=jetzt;return HALT;
      }
      if(m==2)return GERADE;
      return (m&4)?LINKS:RECHTS;
    }
    if(phase==WARTEN){
      if(m!=7 || jetzt-start>6000)return halt();
      if(jetzt-start<300 || wahl==KEINS || jetzt-zeit>4500)return HALT;
      phase=wahl==VOR?QUEREN:VORZIEHEN;start=jetzt;
      return GERADE;
    }
    if(phase==QUEREN){
      if(jetzt-start>450 || m==0 || m==5)return halt();
      if(m!=7){*this=Spur();kombi=true;return regel(m,jetzt);}
      return GERADE;
    }
    if(phase==VORZIEHEN){
      if(jetzt-start<110)return GERADE;
      phase=DREHEN;start=jetzt;
    }
    uint32_t dt=jetzt-start;
    if(dt>(wahl==WENDE?1900u:1100u))return halt();
    if(!(m&2))verlassen=true;
    if(verlassen && dt>(wahl==WENDE?800u:160u) && m==2)mitte++;else mitte=0;
    if(mitte>=2){*this=Spur();kombi=true;return GERADE;}
    return wahl==LI?LINKS:RECHTS;
  }
};
