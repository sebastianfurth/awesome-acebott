#include "QD003/Steuerung.h"
#include "QD003/Spur.h"
#include <cassert>
#include <cstdio>
int main(){
 int abc[3],feld,n=0;
 Referenz ref;
 while(scanf("%d %d %d %d",&abc[0],&abc[1],&abc[2],&feld)==4){
  for(int alt=0;alt<8;alt++){
   int m=ref.muster(abc,alt);
   assert(m==feld);
   for(int drei=0;drei<2;drei++){
     Klassisch k;
     int f=k.regel(m,drei,100);
     assert(f==(feld==4?2:feld==1?3:1));
   }
  }
  ++n;
 }
 printf("%d Messreihen, beide Spurmodi, alle acht Vorgängerzustände OK.\n",n);
}
