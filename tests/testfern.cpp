#include "QD003/Fernbedienung.h"
#include <cassert>
#include <cstdint>
using IR=Fernbedienung;
static uint32_t voll(IR& ir,uint32_t start,uint32_t wert,int jitter=0){
 ir.puls(start);uint32_t t=start+13500+jitter;ir.puls(t);
 for(int i=0;i<32;++i){
   t+=((wert>>i)&1?2250:1125)+(i%2?jitter:-jitter);
   ir.puls(t);
 }
 return t;
}
static void repeat(IR& ir,uint32_t t){ir.puls(t);ir.puls(t+11250);}
int main(){
 uint32_t codes[]={0xB946FF00,0xEA15FF00,0xBB44FF00,0xBC43FF00,0xE916FF00,0xF20DFF00};
 for(int i=0;i<6;i++){
   IR r;uint32_t t=0xffff8000;
   voll(r,t,codes[i],200);assert(!r.fahrt);
   repeat(r,t+110000);assert(r.fahrt==i+1);
   repeat(r,t+220000);assert(r.fahrt==i+1);
   r.ablauf(t+421250);assert(!r.fahrt);
   repeat(r,t+510000);assert(!r.fahrt);
   voll(r,t+640000,codes[i]);voll(r,t+750000,codes[i]);assert(r.fahrt==i+1);
   voll(r,t+860000,0xBF40FF00);assert(!r.fahrt);
   for(int bit=0;bit<32;bit++){
     IR x;voll(x,30000,codes[i]^(uint32_t(1)<<bit));repeat(x,140000);assert(!x.fahrt);
   }
 }
 IR r;repeat(r,50000);assert(!r.fahrt);
 voll(r,200000,codes[0]);repeat(r,310000);assert(r.fahrt==IR::Vor);
 voll(r,420000,codes[1]);assert(!r.fahrt);
 repeat(r,530000);assert(r.fahrt==IR::Zurueck);
 r.puls(640000);r.puls(653500);r.puls(658500);assert(!r.fahrt);
}
