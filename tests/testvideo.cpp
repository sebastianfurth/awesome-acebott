#include "libraries/ACB_CanMV/Empfang.h"
#include <cassert>
#include <zlib.h>
#include <vector>
int fotos=0;uint32_t t=1;
Empfang r;
void sende(char art,std::vector<uint8_t> v,bool kaputt=false){
 uint32_t sum=crc32(0,v.data(),v.size());
 if(kaputt)v[5]^=15;
 uint8_t h[]={0,'N',(uint8_t)art,(uint8_t)v.size(),(uint8_t)(v.size()>>8)};
 for(auto b:h)r.byteIn(b,t);
 for(int i=0;i<4;i++)r.byteIn(sum>>(8*i),t);
 for(auto b:v)r.byteIn(b,t+1);
}
int main(){
 r.bild=[](const uint8_t*,size_t n){assert(n==8192);fotos++;};
 std::vector<uint8_t> v(8192,43);v[0]=255;v[1]=216;v[8190]=255;v[8191]=217;
 uint8_t buf[256];
 sende('J',v,true);assert(!fotos&&!r.lesen(buf));
 sende('A',{3,1,2,3});sende('J',v);assert(fotos==1&&r.lesen(buf)==3&&buf[2]==3);
 sende('A',{4});sende('A',{1,2,3,4});assert(r.lesen(buf)==4);
 sende('A',{7,2});t+=500;
 sende('A',{1,42});assert(r.lesen(buf)==1 && buf[0]==42);
 sende('A',{5,4,3,2,1,0},true);assert(!r.lesen(buf));
}
