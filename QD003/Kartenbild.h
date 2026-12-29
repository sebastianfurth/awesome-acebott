#pragma once
#include "Farbkarte.h"
#include "esp_jpg_decode.h"
static Farbkarte suche;
static Karte gefunden={};
static uint32_t letzteKI=0;
static bool hatKI=false;
static void karteReset(){
 suche.serien=0;gefunden={};hatKI=false;
}
static bool kartenModus(){
 return function_mode==COLOR_RECOG || farbTest ||
        (function_mode==COLOR_TRACKING && (farbe==1 || farbe==3));
}
static bool ersatzNoetig(){
 return kartenModus() && (!hatKI || millis()-letzteKI>450);
}
static size_t leseJpg(void* p,size_t off,uint8_t* buf,size_t len){
 Bild* b=(Bild*)p;
 if(off>b->n || len>b->n-off)return 0;
 if(buf)memcpy(buf,b->jpg+off,len);
 return len;
}
static bool raster(void*,uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t* rgb){
 if(!rgb)return true;
 if(x+w>40 || y+h>30)return false;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++,rgb+=3)
   suche.feld[(j+y)*40+x+i]=Farbkarte::ton(rgb[0],rgb[1],rgb[2]);
 return true;
}
static void kartePruefen(Bild& b){
 if(!ersatzNoetig())return;
 memset(suche.feld,0,sizeof suche.feld);
 if(esp_jpg_decode(b.n,JPG_SCALE_4X,leseJpg,raster,&b)!=ESP_OK){
   suche.serien=0;gefunden={};return;
 }
 gefunden=suche.suche(function_mode==COLOR_TRACKING?farbe:0,millis());
 if(trocken && suche.alt.farbe)Serial.printf("Karte %d x=%d y=%d w=%d h=%d Serie=%d t=%u\n",
  suche.alt.farbe,suche.alt.x,suche.alt.y,suche.alt.w,suche.alt.h,suche.serien,(unsigned)millis());
}
static Karte ersatzKarte(){
 Karte k=gefunden;gefunden={};
 if(!ersatzNoetig()||millis()-suche.letzte>180)return {};
 return k;
}
static void kiTreffer(){
 hatKI=true;letzteKI=millis();suche.serien=0;gefunden={};
}
