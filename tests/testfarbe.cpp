#include "QD003/Farbkarte.h"
#include <cassert>
#include <cstdio>
int main(){
 Farbkarte k;
 assert(!k.ton(18,18,18));assert(!k.ton(73,62,47));assert(!k.ton(80,90,90));
 assert(k.ton(70,25,11)==1);assert(k.ton(18,30,110)==3);
 for(int i=0;i<4;i++){
  for(int x=10;x<18;x++)for(int y=5;y<15;y++)k.feld[y*40+x]=1;
  assert(k.suche(1,i*230).farbe==(i<2?0:1));
 }
 assert(!k.suche(1,1000).farbe);
 assert(!k.ton(16,16,16));assert(!k.ton(15,18,17));assert(k.ton(39,13,9)==1);
 for(int j=0;j<5;j++){
   for(int y=4;y<14;y++)for(int x=20;x<30;x++)k.feld[y*40+x]=1;
   assert(!k.suche(3,1200+j*180).farbe);
 }
 for(int j=0;j<5;j++){
   for(int y=4;y<14;y++)for(int x=20;x<30;x++)k.feld[y*40+x]=3;
   assert(k.suche(3,2200+j*180).farbe==(j<2?0:3));
 }
 for(int j=0;j<5;j++){
   for(int y=4;y<14;y++)for(int x=0;x<10;x++)k.feld[y*40+x]=1;
   assert(!k.suche(1,3200+j*180).farbe);
 }
 for(int j=0;j<5;j++){
   for(int y=10;y<13;y++)for(int x=10;x<13;x++)k.feld[y*40+x]=1;
   assert(!k.suche(1,4200+j*180).farbe);
 }
 unsigned char pixel[3600];
 while(fread(pixel,1,sizeof pixel,stdin)==sizeof pixel){
  Karte a={};
  for(int j=0;j<3;j++){
   for(int i=0;i<1200;i++)k.feld[i]=k.ton(pixel[3*i],pixel[3*i+1],pixel[3*i+2]);
   a=k.suche(0,2000+j*240);
  }
  printf("%d %d %d %d %d\n",a.farbe,a.x,a.y,a.w,a.h);
 }
}
