#pragma once
#include <cstring>
struct Preferences {
 inline static unsigned char speicher[24];
 inline static size_t n=0;
 bool begin(const char*,bool){return true;}
 void end(){}
 bool isKey(const char*){return n!=0;}
 bool remove(const char*){n=0;return true;}
 size_t getBytesLength(const char*){return n;}
 size_t getBytes(const char*,void* p,size_t len){assert(len==n);memcpy(p,speicher,len);return n;}
 size_t putBytes(const char*,const void* p,size_t len){assert(len==sizeof speicher);memcpy(speicher,p,len);return n=len;}
};
