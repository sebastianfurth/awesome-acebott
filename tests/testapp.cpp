#include "QD003/AppEmpfang.h"
#include <cassert>
#include <initializer_list>
int main(){
 AppEmpfang a;
 for(int i=0;i<256;i++){
   for(int b:{255,85,10,0,0,0,0,0,0,1,12,0})assert(!a.byteIn(b,1));
   assert(a.byteIn(i,2) && a.daten[12]==i);
   assert(!a.herz);
   assert(i==0 || appTempo(i)*100/255!=40);
 }
 for(int b:{255,85,255,255,85,0,255,85,6,255,85,7,0,0,0,0,0,0})assert(!a.byteIn(b,5));
 assert(a.byteIn(4,8) && !a.daten[10] && !a.daten[12]);
 assert(!a.verloren(3100,false) && a.verloren(3100,true));
 a.byteIn(200,3300);
 for(int b:{255,85,7,0,0,0,0,0,0})assert(!a.byteIn(b,3301));
 assert(a.byteIn(3,3302));assert(a.verloren(6303,false));
 for(int b:{255,85,10,0,0,0})assert(!a.byteIn(b,6400));
 for(int b:{255,85,7,0,0,0,0,0,0})assert(!a.byteIn(b,7001));
 assert(a.byteIn(5,7001));
 for(int b:{255,85,8,0,0,0,0,0,0,99,35})assert(!a.byteIn(b,7200));
 a.byteIn(200,0xffffff00u);assert(!a.verloren(0,false)&&a.verloren(3000,false));
}
