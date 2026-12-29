#include <cassert>
#include <cstdint>
#include <string>
#define IRAM_ATTR
using portMUX_TYPE=int;
constexpr int portMUX_INITIALIZER_UNLOCKED=0;
void portENTER_CRITICAL_ISR(int*){}
void portEXIT_CRITICAL_ISR(int*){}
void portENTER_CRITICAL(int*){}
void portEXIT_CRITICAL(int*){}
constexpr int INPUT_PULLUP=1,FALLING=2;
void pinMode(int pin,int mode){assert(pin==4 && mode==INPUT_PULLUP);}
int digitalPinToInterrupt(int pin){return pin;}
void (*edge)();
void attachInterrupt(int pin,void (*callback)(),int mode){
 assert(pin==4 && mode==FALLING);edge=callback;
}
uint32_t zeit;
uint32_t micros(){return zeit;}
enum {Stop,Forward,Backward,Contrarotate,Clockwise,Move_Left,Move_Right};
struct Motor {
 int cmd=Stop,leistung=0;
 void Move(int c,int v){cmd=c;leistung=v;}
} Acebott;
int richtung=0;
struct Log {void println(const char*){} void printf(const char*,...){} } Serial;
std::string status;
void melden(const char* text){status=text;}
#include "QD003/Empfaenger.h"
void impuls(uint32_t t){zeit=t;edge();}
void halten(uint32_t start,bool probe=false){
 uint32_t t=start;
 impuls(t);t+=13500;impuls(t);
 for(int i=0;i<32;++i){t+=(0xB946FF00u>>i)&1?2250:1125;impuls(t);}
 Fern::tick(false,probe);
 assert(Acebott.cmd==Stop);
 impuls(start+110000);impuls(start+121250);Fern::tick(false,probe);
}
int main(){
 Fern::begin();
 halten(100000,true);assert(Acebott.cmd==Stop && status=="Vorwärts");
 Fern::tick(true,true);
 halten(400000);assert(Acebott.cmd==Forward && Acebott.leistung==190);
 Fern::tick(true,false);assert(Acebott.cmd==Stop && !richtung);
 impuls(620000);impuls(631250);Fern::tick(false,false);assert(Acebott.cmd==Stop);
 halten(800000);zeit+=190000;Fern::tick(false,false);assert(Acebott.cmd==Stop);
 halten(1200000);assert(Acebott.cmd==Forward);
 for(int i=0;i<80;i++)impuls(zeit+100);
 Fern::tick(false,false);assert(Acebott.cmd==Stop);
}
