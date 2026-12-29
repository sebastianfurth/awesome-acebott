#pragma once
#include <esp_http_server.h>
#include <atomic>
static std::atomic<uint32_t> farbZeit{0};
static std::atomic<int> irLinks{0},irMitte{0},irRechts{0},irBits{0},irModus{0};
static std::atomic<int> kalAuftrag{0},kalStatus{0};
static std::atomic<bool> schilder{false};
static std::atomic<bool> irKal{false};
static std::atomic<bool> farbTest{false};
static QueueHandle_t meldungen;
struct Meldung { uint32_t zeit; char text[90]; };
static void melden(String wort){
  wort.trim();
  static const char* const t[][2]={{"Red","Rot"},{"Green","Grün"},{"Blue","Blau"},{"Yellow","Gelb"},{"Black","Schwarz"},{"White","Weiß"},{"Aeroplane","Flugzeug"},{"Airplane","Flugzeug"},{"Boat","Boot"},{"Cow","Kuh"},{"Diningtable","Esstisch"},{"Horse","Pferd"},{"Motorbike","Motorrad"},{"Pottedplant","Topfpflanze"},{"Sheep","Schaf"},{"Sofa","Sofa"},{"Train","Zug"},{"Tvmonitor","Bildschirm"},{"Bottle","Flasche"},{"Motorcycle","Motorrad"},{"Bike","Fahrrad"},{"Bicycle","Fahrrad"},{"Car","Auto"},{"Bus","Bus"},{"Dog","Hund"},{"Cat","Katze"},{"Person","Person"},{"Chair","Stuhl"},{"Bird","Vogel"},{"Stop","Stopp"},{"Limiting","Geschwindigkeitsbegrenzung"},{"Whistle","Hupen"},{"Turn_Around","Wenden"},{"Turn_Right","Rechts abbiegen"},{"Turn_Left","Links abbiegen"},{"Go_Straight","Geradeaus"},{"Straight","Geradeaus"},{"Left","Links abbiegen"},{"Right","Rechts abbiegen"},{"No_Entry","Durchfahrt verboten"},{"Throughout","Durchfahrt verboten"},{"None","Nichts erkannt"}};
  for(auto &p:t) if(wort.equalsIgnoreCase(p[0])) { wort=p[1];break; }
  if(wort.startsWith("Class")) wort="Klasse "+wort.substring(5);
  if(wort.startsWith("ID")) wort="Gesicht "+wort.substring(2);
  if(!wort.length()) return;
  Meldung m={millis(),{}};
  wort.toCharArray(m.text,sizeof m.text);
  if(meldungen) xQueueOverwrite(meldungen,&m);
  Serial.println(m.text);
}
#include "Web.h"
static std::atomic<bool> appAktiv{false};
static esp_err_t anzeigen(httpd_req_t *r){
  httpd_resp_set_hdr(r,"Cache-Control","no-store");
  if(r->method==HTTP_POST){
    if(strcmp(r->uri,"/farbe")){
      char h[8]={};
      if(httpd_req_get_hdr_value_str(r,"X-QD003",h,sizeof h)!=ESP_OK || strcmp(h,"IR") || appAktiv || farbTest || kalAuftrag!=0)
        return httpd_resp_send_err(r,HTTPD_400_BAD_REQUEST,"Belegt");
      if(!strcmp(r->uri,"/kombi")){schilder=!schilder.load();return httpd_resp_sendstr(r,"OK");}
      kalAuftrag=!strcmp(r->uri,"/hell")?1:!strcmp(r->uri,"/standard")?3:2;
      return httpd_resp_sendstr(r,"OK");
    }
    if(!appAktiv){farbZeit=millis();farbTest=true;}
    return httpd_resp_sendstr(r,"OK");
  }
  // Language-independent status fields plus the current detection. Keep /wert for diagnostics.
  if(!strcmp(r->uri,"/state")){
    Meldung m={};
    bool frisch=xQueuePeek(meldungen,&m,0)==pdTRUE && millis()-m.zeit<1600;
    char data[180];
    snprintf(data,sizeof data,"%d %d %d %d %d %d %d %d %d %d %d\n%s",
        int(appAktiv.load()),int(farbTest.load()),kalAuftrag.load(),
        int(schilder.load()),int(irKal.load()),kalStatus.load(),irModus.load(),
        irBits.load(),irLinks.load(),irMitte.load(),irRechts.load(),frisch?m.text:"");
    httpd_resp_set_type(r,"text/plain; charset=utf-8");
    return httpd_resp_sendstr(r,data);
  }
  if(!strcmp(r->uri,"/wert")){
    Meldung m={};
    bool frisch=xQueuePeek(meldungen,&m,0)==pdTRUE && millis()-m.zeit<1600;
    String s=appAktiv?"App verbunden":(farbTest?"Farbtest läuft":"Kamera");
    s+="\n";if(frisch)s+=m.text;
    const char* modi[]={"Bereit","Spur 1","Spur 2","Warte auf Schild","Halt · Stopp drücken und neu starten","Spur und Schilder"};
    int bits=irBits.load();
    s+="\n";
    for(int i=0;i<3;i++){
      s+=i==0?"L ":i==1?"   M ":"   R ";
      s+=(bits&(4>>i))?"● ":"○ ";
      s+=String(i==0?irLinks.load():i==1?irMitte.load():irRechts.load());
    }
    s+="\n";s+=modi[irModus.load()];s+=irKal?" · kalibriert":" · Standardwerte";
    const char* status[]={"Zuerst Weiß messen.","Weiß erfasst. Jetzt Schwarz messen.","Zu viel Bewegung. Weiß erneut messen.","Kontrast zu gering oder Messung unruhig. Alle drei Sensoren auf die dunkle Fläche stellen. Bisherige Werte bleiben erhalten.","Kalibrierung gespeichert.","Speichern fehlgeschlagen.","Standardwerte aktiv."};
    int k=kalStatus.load();
    s+="\n";s+=appAktiv?"App zuerst schließen.":farbTest?"Farbtest abwarten.":status[k];
    s+="\n";s+=(appAktiv||farbTest||kalAuftrag!=0)?"0":(k==1||k==3)?"2":"1";
    s+="\n";s+=schilder?"1":"0";
    httpd_resp_set_type(r,"text/plain; charset=utf-8");
    return httpd_resp_sendstr(r,s.c_str());
  }
  httpd_resp_set_type(r,"text/html; charset=utf-8");
  httpd_resp_set_hdr(r,"Content-Encoding","gzip");
  return httpd_resp_send(r,reinterpret_cast<const char*>(seite),sizeof seite);
}
static void anzeigeStart(){
  meldungen=xQueueCreate(1,sizeof(Meldung));
  httpd_handle_t h=nullptr;
  httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();
  cfg.lru_purge_enable=true;
  if(!meldungen||httpd_start(&h,&cfg)!=ESP_OK)return;
  for(auto pfad:{"/","/wert","/farbe","/hell","/dunkel","/kombi","/standard","/state"}){
    httpd_uri_t u={};u.uri=pfad;u.method=(!strcmp(pfad,"/")||!strcmp(pfad,"/wert")||!strcmp(pfad,"/state"))?HTTP_GET:HTTP_POST;u.handler=anzeigen;
    httpd_register_uri_handler(h,&u);
  }
  Serial.println("Dashboard bereit");
}

// USB stand test only. Compare the HTTP response with the page in flash.
static bool dashboardTest(){
  WiFiClient web;
  web.setTimeout(2);
  if(!web.connect(WiFi.softAPIP(),80,1000))return false;
  web.print("GET / HTTP/1.0\r\nHost: 192.168.4.1\r\nAccept-Encoding: gzip\r\nConnection: close\r\n\r\n");
  if(web.readStringUntil('\n').indexOf(" 200 ")<0)return false;
  bool gzip=false;
  for(int n=0;n<24;n++){
    String line=web.readStringUntil('\n');
    line.trim();
    if(!line.length())break;
    if(line.equalsIgnoreCase("Content-Encoding: gzip"))gzip=true;
  }
  if(!gzip)return false;
  uint8_t part[256];
  for(size_t offset=0;offset<sizeof seite;){
    size_t n=sizeof seite-offset;
    if(n>sizeof part)n=sizeof part;
    if(web.readBytes(part,n)!=n || memcmp(part,seite+offset,n))return false;
    offset+=n;
  }
  return true;
}
