#pragma once
#include <stdint.h>
#include <string.h>
struct Empfang {
 uint8_t daten[8192],kopf[9],ki[256];
 uint16_t pos=0,n=0,anz=0;
 uint32_t zeit=0,kiZeit=0,fehler=0;
 void (*bild)(const uint8_t*,size_t)=nullptr;
 void reset(){pos=0;anz=0;}
 void byteIn(uint8_t b,uint32_t t){
   if(pos && t-zeit>250){reset();fehler++;}
   zeit=t;
   if(pos<9){
    if(!pos && b)return;
    if((pos==1 && b!='N') || (pos==2 && b!='A' && b!='J')){pos=b?0:1;return;}
    kopf[pos++]=b;
    if(pos==9){
      n=kopf[3]+256*kopf[4];
      if(!n||n>sizeof daten){fehler++;reset();}
    }
    return;
   }
   daten[pos++-9]=b;
   if(pos!=n+9)return;
   pos=0;
   uint32_t crc=~0u,want;
   memcpy(&want,kopf+5,4);
   for(int i=0;i<n;++i){
    crc^=daten[i];
    for(int j=0;j<8;++j)crc=(crc>>1)^((crc&1)?0xedb88320u:0);
   }
   if(~crc!=want){reset();fehler++;return;}
   if(kopf[2]=='J'){
    if(n>=100 && daten[0]==255 && daten[1]==216 && daten[n-2]==255 && daten[n-1]==217 && bild)bild(daten,n);
   }else{
    if(anz && (anz>=ki[0]+1 || t-kiZeit>250))anz=0;
    kiZeit=t;
    if(anz+n>sizeof ki){anz=0;fehler++;return;}
    memcpy(ki+anz,daten,n);anz+=n;
   }
 }
 int lesen(uint8_t* out){
   if(!anz || anz!=ki[0]+1)return 0;
   int len=ki[0];anz=0;
   memset(out,0,256);memcpy(out,ki+1,len);return len;
 }
};
