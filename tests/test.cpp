#include "QD003/Schilder.h"
#include "QD003/Steuerung.h"
#include "QD003/Spur.h"
#include "QD003/Ziel.h"
#include <cassert>
#include <initializer_list>
int main(){
 for(int a:{4,3,5,3})assert(appPaket(10,a,0));
 assert(!appPaket(9,4,0));assert(!appPaket(10,1,2));assert(!appPaket(12,1,12));
 for(int d:{2,6,12,35,50})assert(appPaket(13,1,d));
 Klassisch k;
 assert(k.regel(0,false,5)==1);assert(k.regel(0,false,800)==0);
 assert(k.regel(0,true,810)==0);assert(k.regel(2,true,830)==1);
 assert(k.regel(4,true,850)==2);assert(k.regel(1,true,870)==3);assert(k.regel(7,true,890)==0);
 Referenz ref;int weiss[]={160,307,115},linie[]={115,4095,169};assert(ref.muster(weiss,0)==0);assert(ref.muster(linie,0)==2);
 Ziel z;assert(z.bild(145,24,29,0)==Ziel::RUHE);assert(z.bild(145,24,29,110)==Ziel::RUHE);
 assert(z.bild(140,40,44,120)==Ziel::RUHE);assert(z.bild(140,40,44,220)==Ziel::VOR);
 assert(z.bild(145,24,29,300)==Ziel::VOR);
 assert(z.pruefe(650)==Ziel::RUHE);
 for(int i=1;i<=3;i++)z.bild(100,120,135,500+i*100);
 assert(z.kurs==Ziel::ZURUECK);
 z=Ziel();z.bild(245,44,55,0);assert(z.bild(245,44,55,100)==Ziel::RECHTS);
 z=Ziel();z.bild(10,35,60,0);assert(z.bild(10,35,60,110)==Ziel::LINKS);
 z=Ziel();z.bild(10,300,101,0);assert(z.bild(10,300,101,120)==Ziel::RUHE);
 z=Ziel();for(int i=1;i<=20;i++){int h=35+i*2;z.bild(140,40,h,140*i);if(i>1)assert(z.kurs==Ziel::VOR);}
 for(int i=1;i<6;i++)z.bild(140,40,101,2800+i*120);
 assert(z.kurs==Ziel::RUHE);assert(z.pruefe(4000)==Ziel::RUHE);
 z=Ziel();z.bild(110,100,107,0);assert(z.bild(110,100,107,130)==Ziel::RUHE);
 assert(z.bild(110,100,85,260)==Ziel::VOR);
 assert(z.leistung(Ziel::RUHE,260)==225);assert(z.leistung(Ziel::VOR,430)==185);
 assert(z.bild(110,100,114,460)==Ziel::RUHE);assert(z.leistung(Ziel::VOR,460)==0);
 Schilder a;a.gesehen(Schilder::VOR,20);assert(!a.fahren(50));
 a.gesehen(Schilder::VOR,190);assert(a.fahren(191)==Schilder::VOR);
 for(int i=2;i<40;i++){a.gesehen(Schilder::VOR,i*170);if(i>8)assert(!a.fahren(i*170));}
 a.gesehen(Schilder::RE,7000);a.gesehen(Schilder::RE,7140);assert(a.fahren(7200)==Schilder::RE);
 a.gesehen(Schilder::SPERRE,7210);assert(!a.fahren(7211));

 Kameraspur vis;
 assert(vis.regel(false,0,1)==0);
 assert(vis.regel(true,-12,10)==4);
 assert(vis.regel(true,-9,20)==4);
 assert(vis.regel(true,2,30)==1);
 assert(vis.regel(false,2,350)==0);
 assert(vis.regel(true,51,360)==3);
 assert(vis.regel(true,60,370)==0);
 assert(vis.regel(true,0,0xfffffff0)==1);
 assert(vis.regel(false,0,320)==0);
 Spur sp;sp.kombi=true;
 sp.schild(Spur::LI,50);sp.schild(Spur::LI,200);
 assert(sp.regel(7,300)==Spur::HALT);
 assert(sp.regel(7,610)==Spur::GERADE);
 assert(sp.regel(0,760)==Spur::LINKS);
 assert(sp.regel(2,980)==Spur::LINKS);
 assert(sp.regel(2,1010)==Spur::GERADE);
 sp.schild(Spur::SPERRE,1020);assert(sp.regel(2,1030)==Spur::HALT);
}
