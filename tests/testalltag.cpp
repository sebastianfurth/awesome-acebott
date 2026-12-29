#include "QD003/Schilder.h"
#include "QD003/Spur.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>
int main(){
 using S=Schilder;
 assert(S::lesen(" Turn-Left\r")==S::LI && S::lesen("turn right")==S::RE);
 assert(S::lesen("Throughout")==S::SPERRE && S::lesen("No_Entry")==S::SPERRE);
 assert(S::lesen("Stop")==S::SPERRE && S::lesen("Turn_Around")==S::WENDE);
 assert(!S::lesen("Right now") && !S::lesen("None"));
 S a;unsigned t=0,last=0,starts=0,n=0;
 std::ifstream in("schilder.txt");std::string tag;
 while(in>>t>>tag){
   for(unsigned j=last+1;j<t;j++)a.fahren(j);
   bool frei=!a.fahren(t);
   a.gesehen(S::lesen(tag.c_str()),t);
   if(frei && a.fahren(t))starts++;
   last=t;n++;
 }
 assert(n==34 && starts==1);
 a.gesehen(S::VOR,last+2500);assert(!a.fahren(last+2501));
 a.gesehen(S::VOR,last+3500);assert(a.fahren(last+3501)==S::VOR);
 a.gesehen(S::LI,last+3700);a.gesehen(S::LI,last+3900);
 assert(a.fahren(last+3901)==S::VOR);
 a.gesehen(S::SPERRE,last+3902);assert(!a.fahren(last+3903));
 a.gesehen(S::RE,last+8000);a.gesehen(S::RE,last+8300);assert(!a.fahren(last+8301));
 Spur s;s.kombi=true;s.schild(Spur::RE,10);s.schild(Spur::RE,990);
 assert(!s.regel(7,995));assert(s.regel(7,1300)==Spur::GERADE);
 assert(s.regel(0,1500)==Spur::RECHTS);s.schild(Spur::SPERRE,1501);
 assert(!s.regel(0,1502));
 Referenz r;int gut[]={15,25,30},schlecht[]={75,80,40};
 for(int i=0;i<3;i++)r.dunkel[i]=r.hell[i]+200;
 assert(r.stabil(gut,gut));assert(!r.stabil(gut,schlecht));
 for(int i=0;i<3;i++){
   int m[]={115,185,95};m[i]+=150;
   for(int a=0;a<8;a++)assert(r.muster(m,a)==(4>>i));
 }
 r.dunkel[0]=126;assert(!r.stabil(gut,gut));
 r.dunkel[0]=0;r.hell[0]=500;assert(!r.stabil(gut,gut));
 printf("%u Schildmeldungen, %u Start, Halt und schwacher Kontrast OK\n",n,starts);
}
