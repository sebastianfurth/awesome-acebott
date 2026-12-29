#pragma once
#include <string>
#include <stdint.h>
struct String:std::string{
 using std::string::string;
 String(const std::string& s):std::string(s){}
 String(uint8_t n):std::string(std::to_string(n)){}
};
struct HardwareSerial{
 void begin(int,int=0,int=0,int=0){}
 void setRxBufferSize(int){}
 void write(const uint8_t*,size_t){}
 void write(char){}
 void println(){}
};
inline HardwareSerial Serial,Serial1;
constexpr int SERIAL_8N1=0;
inline void delay(int){}
