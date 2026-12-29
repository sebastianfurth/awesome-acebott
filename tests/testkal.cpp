#include <cassert>
#include <algorithm>
#include "QD003/Steuerung.h"
using std::min;
using std::max;
struct { void printf(const char*,...){}
 void println(const char*){} } Serial;
bool irKal;
int irLinks,irMitte,irRechts,irBits,kalStatus,probe;
enum {Left_Line,Center_Line,Right_Line};
int analogRead(int pin){return probe+20*pin;}
uint32_t millis(){return 123;}
void delay(int){}
#include "kal.h"
int main(){
 probe=200;kalibriere('H');assert(weiss);
 probe=400;kalibriere('D');assert(kalStatus==4 && irKal);
 ref=Referenz();ladeIR();assert(ref.dunkel[2]==440);
 probe=500;kalibriere('H');probe=514;kalibriere('D');assert(kalStatus==3);
 ladeIR();assert(ref.dunkel[2]==440);
 kalibriere('S');assert(!irKal && !weiss && kalStatus==6 && ref.dunkel[2]==4095);
 assert(Preferences::n==0);
}
