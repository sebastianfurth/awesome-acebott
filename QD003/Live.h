#pragma once
#include "img_converters.h"
#include "fb_gfx.h"
#include "esp_heap_caps.h"
struct Feld {int x,y,w,h;uint32_t zeit;};
static QueueHandle_t felder;
static std::atomic<int> neigAnzeige{90},kameraTaste{0},liveModus{0},richtung{0};
static void position(int x,int y,int w,int h){
 if(!felder||x<0||y<0||w<=0||h<=0||x+w>320||y+h>240)return;
 Feld p={x,y,w,h,millis()}; xQueueOverwrite(felder,&p);
}
struct JpegPuffer {uint8_t *daten;size_t n;bool ok;};
static size_t blockJpeg(void* arg,size_t index,const void* bytes,size_t len){
 JpegPuffer *b=(JpegPuffer*)arg;
 if(index+len>10000){b->ok=false;return 0;}
 if(len){memcpy(b->daten+index,bytes,len);b->n=index+len;}
 return len;
}
static size_t zeichne(uint8_t *pixel,uint8_t *jpg){
 memset(pixel,22,160*120);
 fb_data_t f={160,120,1,FB_GRAY,pixel};
 auto r=[&](int x,int y,int w,int h,int grau){
  if(x>=0&&y>=0&&x+w<=160&&y+h<=120&&w>0&&h>0)
   for(int i=0;i<h;i++)memset(pixel+(y+i)*160+x,grau,w);
 };
 for(int x=20;x<160;x+=20)r(x,18,1,82,50);
 for(int y=19;y<=99;y+=20)r(0,y,160,1,50);
 r(72,59,17,1,150);r(80,51,1,17,150);
 Feld p={};Meldung m={};
 bool ziel=felder&&xQueuePeek(felder,&p,0)==pdTRUE&&millis()-p.zeit<520;
 bool wort=meldungen&&xQueuePeek(meldungen,&m,0)==pdTRUE&&millis()-m.zeit<1200;
 if(ziel){
   int x=p.x/2,y=18+p.y*82/240,w=max(2,p.w/2),h=max(2,p.h*82/240);
   w=min(w,160-x);h=min(h,100-y);
   r(x,y,w,2,245);r(x,y+h-2,w,2,245);r(x,y,2,h,245);r(x+w-2,y,2,h,245);
   r(x+w/2-2,y+h/2-2,5,5,245);
 }
 r(0,0,160,17,4);r(0,101,160,19,4);
 const char* modi[]={"Bereit","Spur 1","Spur 2","Schild?","Halt","Kombi"};
 const char* titel=irModus?modi[irModus.load()]:(liveModus==35?"Folgen":liveModus==33?"Farbe":liveModus==34?"Objekte":liveModus==39?"Gesicht":"K210");
 String label=wort?String(m.text):String(titel);
 label.replace("ü","ue");label.replace("ä","ae");label.replace("ß","ss");
 for(unsigned i=0;i<label.length();i++)if(label[i]<32||label[i]>126)label[i]='?';
 if(label=="K210")label="KI  LIVE";
 if(label=="Durchfahrt verboten")label="STOPP";
 if(label=="Rechts abbiegen")label="Rechts";
 if(label=="Links abbiegen")label="Links";
 if(label=="Spur und Schilder")label="Kombi";
 if(liveModus==35){
   const char* aktion[]={"Halt","Vor","Zurueck","Links","Rechts"};
   int k=richtung.load();
   label=(k>=1&&k<=4)?aktion[k]:(ziel?"Halt":"Suche");
   if(ziel)label+=" "+String(p.h);
 }
 label=label.substring(0,10);
 fb_gfx_print(&f,(160-14*(int)label.length())/2,1,0xffffffff,label.c_str());
 if(!ziel){
   int dir=richtung.load();
   if(dir>0&&dir<=10){
     const int dx[]={0,0,0,-1,1,-1,-1,1,1,-1,1};
     const int dy[]={0,-1,1,0,0,-1,1,-1,1,0,0};
     int a=dx[dir],b=dy[dir];
     for(int i=-12;i<=20;i++)r(78+i*a,57+i*b,4,4,245);
     for(int i=0;i<10;i++)for(int j:{-1,1})
       r(78+(20-i)*a+j*i*b,57+(20-i)*b-j*i*a,4,4,245);
   }
 }
 fb_gfx_print(&f,3,102,0xffffffff,"IR");
 for(int i=0;i<3;i++){
   r(33+i*15,106,11,10,110);
   r(34+i*15,107,9,8,(irBits.load()&(4>>i))?255:12);
 }
 char grad[10];snprintf(grad,sizeof grad,"%3d",neigAnzeige.load());
 fb_gfx_print(&f,96,102,0xffffffff,grad);
 r(140,103,6,6,250);r(141,104,4,4,4);
 JpegPuffer b={jpg,0,true};
 bool ok=fmt2jpg_cb(pixel,19200,160,120,PIXFORMAT_GRAYSCALE,80,blockJpeg,&b);
 return ok&&b.ok?b.n:0;
}
static std::atomic<bool> videoAn{false};
static QueueHandle_t bilder;
struct Bild {uint32_t zeit;size_t n;uint8_t jpg[8192];};
static void kartePruefen(Bild&);
static void neuesBild(const uint8_t* d,size_t n){
 static Bild b;
 b.zeit=millis();b.n=n;memcpy(b.jpg,d,n);
 if(bilder)xQueueOverwrite(bilder,&b);
 kartePruefen(b);
}
static void videoTask(void*){
 WiFiServer a(82),b(81);
 a.begin();b.begin();
 Serial.println("Livebild bereit auf 82 und 81");
 for(;;){
   auto c=a.available();int port=82;
   if(!c){c=b.available();port=81;}
   if(!c){delay(30);continue;}
   c.setTimeout(1);
   String request=c.readStringUntil('\n');
   Serial.printf("Video %d %.64s\n",port,request.c_str());
   uint32_t t=millis();
   while(c.connected() && millis()-t<850){
    String line=c.readStringUntil('\n');if(line.length()<2)break;
   }
   if(!request.startsWith("GET ")){c.stop();continue;}
   uint8_t* mem=(uint8_t*)malloc(29200);
   if(!mem){Serial.println("Video Speicher fehlt");c.stop();continue;}
   bool foto=request.indexOf("capture")>=0;
   const char *grenze="123456789000000000000987654321";
   if(!foto)c.printf("HTTP/1.1 200 OK\r\nCache-Control: no-cache\r\nAccess-Control-Allow-Origin: *\r\nContent-Type: multipart/x-mixed-replace;boundary=%s\r\nConnection: close\r\n\r\n",grenze);
   unsigned frames=0;
   videoAn=true;
   uint32_t warten=millis();
   bool echt=false;
   while(c.connected()){
     Bild* neu=(Bild*)mem;
     size_t n=0;
     if(bilder && xQueueReceive(bilder,neu,pdMS_TO_TICKS(120)) && millis()-neu->zeit<550){
       n=neu->n;memcpy(mem+19200,neu->jpg,n);
       if(!echt)Serial.printf("K210 Live JPEG %u Bytes\n",(unsigned)n);
       echt=true;warten=millis();
     }else{
       if(millis()-warten<1100)continue;
       echt=false;n=zeichne(mem,mem+19200);
     }
     if(!n){Serial.println("JPEG Fehler");break;}
     if(!frames)Serial.printf("JPEG %u Bytes Heap %u\n",(unsigned)n,ESP.getFreeHeap());
     if(foto)c.print("HTTP/1.1 200 OK\r\nConnection: close\r\n");
     else c.printf("\r\n--%s\r\n",grenze);
     c.printf("Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",(unsigned)n);
     if(c.write(mem+19200,n)!=n)break;
     frames++;
     if(foto)break;
     if(!echt)delay(120);
   }
   videoAn=false;free(mem);c.stop();Serial.printf("Video Ende %u Bilder\n",frames);
 }
}
static void videoStart(){
 bilder=xQueueCreate(1,sizeof(Bild));
 felder=xQueueCreate(1,sizeof(Feld));
 if(xTaskCreatePinnedToCore(videoTask,"KI-Grafik",8192,nullptr,1,nullptr,0)!=pdPASS)Serial.println("Video nicht gestartet");
}
