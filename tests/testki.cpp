#include "libraries/ACB_CanMV/ACB_CanMV.cpp"
#include <cassert>
int main(){
 ACB_CanMV c{}; c.init(21,22);
 auto paket=[&](int kopf,std::string daten){
   int n=kopf+daten.size();assert(n<=255);
   c.rx.anz=n+1;c.rx.ki[0]=n;
   memset(c.rx.ki+1,0,kopf);memcpy(c.rx.ki+1+kopf,daten.data(),daten.size());
 };
 paket(6,"A");assert(c.qrcode_recognize()&&c.getTag()=="A");
 paket(6,"12");assert(c.barcode_recognize()&&c.getTag()=="12");
 paket(6,"");assert(!c.barcode_recognize());
 paket(6,std::string(249,'X'));assert(c.qrcode_recognize()&&c.getTag().length()==249);
 paket(9,"");assert(!c.face_recognize());
 paket(9,"\x02");assert(c.face_recognize()&&c.getTag()=="ID2");
 paket(9,"Dog");assert(c.image_recognize()&&c.getTag()=="Dog");
 paket(9,"Go_Straight");assert(c.Traffic_recognize()&&c.getTag()=="Go_Straight");
 paket(9,"Red");assert(c.color_recognize(1,85,65)&&c.getTag()=="Red");
 paket(9,"Red");assert(!c.visual_patrol());
 paket(0,"<");assert(c.visual_patrol()&&c.Visual_data()==0);
 paket(0,"\x07");assert(c.number_recognize()&&c.getTag()=="7");
 paket(0,"\x03");assert(c.machine_learning()&&c.getTag()=="Class3");
}
