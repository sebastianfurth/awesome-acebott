#include "QD003/Spur.h"
#include "QD003/Steuerung.h"
#include <cassert>
#include <initializer_list>
int main(){
 Referenz ref;assert(ref.gueltig());
 int l[]={4095,186,96},m[]={115,4095,169},r[]={112,1083,4095},rand[]={122,1513,4095};
 for(int alt=0;alt<8;alt++){
   assert(ref.muster(l,alt)==4);assert(ref.muster(m,alt)==2);
   assert(ref.muster(r,alt)==1);assert(ref.muster(rand,alt)==1);
 }
 int v[]={115,2100,95};assert(ref.muster(v,0)==0);assert(ref.muster(v,2)==2);
 int weiss[]={115,185,95};assert(ref.muster(weiss,7)==0);
 assert(kameraWinkel(0)==30&&kameraWinkel(35)==35&&kameraWinkel(180)==150);
 assert(kameraWinkel(94)==90&&kameraWinkel(90)==90);
 for(int i=1;i<=180;i++)assert(kameraWinkel(i)>=kameraWinkel(i-1));
 for(bool drei:{false,true}){
  Klassisch k;
  for(int m=0;m<8;m++){
   Klassisch neu;
   int erwartung[]={drei?0:1,3,1,5,2,0,4,0};
   assert(neu.regel(m,drei,1)==erwartung[m]);
  }
  assert(k.regel(2,drei,1)==1);
  assert(k.regel(6,drei,30)==4);
  assert(k.regel(4,drei,60)==2);
  assert(k.regel(0,drei,90)==2);
  assert(k.regel(0,drei,155)==(drei?0:1));
  assert(k.regel(0,drei,500)==0);
  assert(k.regel(3,drei,510)==5);
  assert(k.regel(7,drei,530)==0);
  assert(k.regel(0,drei,550)==0);
  assert(k.regel(2,drei,570)==1);
 }
 for(int w=0;w<6;w++){
   Radpaar r=raeder(w,false);
   if(w==0)assert(!r.links&&!r.rechts);
   if(w==2||w==4)assert(r.links<r.rechts);
   if(w==3||w==5)assert(r.links>r.rechts);
   if(w>=4)assert(r.links>0&&r.rechts>0);
 }
 assert(raeder(1,true).links==210&&raeder(1,false).links==180);
}
