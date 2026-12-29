#pragma once
#include <stdint.h>
struct Karte {int farbe,x,y,w,h;};
struct Farbkarte {
 uint8_t feld[1200]={};
 uint16_t liste[1200];
 Karte alt={};
 int serien=0;
 uint32_t letzte=0;
 static int ton(int r,int g,int b){
  if(r>=33 && r>2*g && r>2*b && r-g>=20 && r-b>=23)return 1;
  if(b>=55 && b>2*r && b*10>g*16 && b-g>=28 && b-r>=32)return 3;
  return 0;
 }
 void add(int p,int c,int &n){
   if(feld[p]==c){feld[p]=0;liste[n++]=p;}
 }
 Karte suche(int wunsch,uint32_t t){
   Karte best={};int groesse=0;
   // Nur zusammenhängende Flächen im Bild, außerhalb der Statusleiste.
   for(int i=40;i<1000;i++){
     int c=feld[i];if(!c || (wunsch && c!=wunsch))continue;
     int n=0,x1=40,x2=0,y1=25,y2=0;
     add(i,c,n);
     for(int j=0;j<n;j++){
       int p=liste[j],x=p%40,y=p/40;
       if(x<x1)x1=x;
       if(x>x2)x2=x;
       if(y<y1)y1=y;
       if(y>y2)y2=y;
       if(x)add(p-1,c,n);
       if(x<39)add(p+1,c,n);
       if(y>1)add(p-40,c,n);
       if(y<24)add(p+40,c,n);
     }
     int w=x2-x1+1,h=y2-y1+1;
     if(n<20||n<=groesse||w<4||h<4||x1<1||x2>38||y1<2||y2>23)continue;
     if(10*w<7*h||10*h<7*w||n*10<w*h*7)continue;
     groesse=n;best={c,x1*8,y1*8,w*8,h*8};
   }
   int dx=best.x-alt.x,dy=best.y-alt.y;
   if(!best.farbe || best.farbe!=alt.farbe || t-letzte>400 || dx*dx+dy*dy>48*48)serien=0;
   alt=best;letzte=t;
   if(best.farbe && serien<3)serien++;
   return serien>=3?best:Karte{};
 }
};
