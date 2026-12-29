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
static const char seite[] PROGMEM=R"HTML(<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>ACEBOTT · Kamera</title>
<style>body{background:#102039;color:#f6fafc;font:18px/1.5 system-ui;margin:8vh auto;padding:0 6vw;max-width:540px}header{color:#7eead0;font-weight:700;letter-spacing:.1em}h1{font-size:clamp(34px,8vw,60px);overflow-wrap:anywhere;line-height:1.15}section{border-block:1px solid #53667c;margin:24px 0;padding:16px 0}button{background:#80edd1;color:#102039;font:inherit;font-weight:650;padding:13px 18px;border:0;border-radius:12px;margin:6px 6px 6px 0}button+button{background:#dce7fe}p{color:#c3d1e4}small{color:#90aeca}</style>
<header>ACEBOTT · QD003</header><section><small id="status">Kamera</small><h1 id="tag">Bereit</h1></section>
<button id="test">Farbtest starten</button><button id="ton">Ton einschalten</button>
<p>Für den Farbtest die App schließen. Zeige der Kamera bei Tageslicht nacheinander eine rote, grüne und blaue Fläche in der Bildmitte. Der Test endet nach 30 Sekunden.</p>
<p>Für andere Erkennungen die App auf einem zweiten Gerät im Bot-WLAN nutzen. Die Stimme kommt aus diesem Browser.</p>
<details><summary>IR-Fernbedienung</summary><p>App schließen und eine Pfeiltaste kurz gedrückt halten. Links und rechts drehen den Bot. Mit 1 und 3 fährt er seitwärts. Loslassen zum Anhalten. Während der App-Steuerung, des Farbtests und der Kalibrierung ist die Fernbedienung gesperrt.</p></details>
<section><b>Spursensoren</b><p id="ir">Warte auf Messung</p><small id="spur"></small><details><summary>Sensoren kalibrieren</summary>
<p>App schließen und den Bot auf den Rädern stehen lassen. Zuerst alle drei Sensoren auf den hellen Untergrund stellen, danach quer auf das dunkle Spurmaterial. Bei jeder Messung kurz stillhalten. Nach der ersten Messung bleibt die Fernbedienung bis zum Speichern oder für maximal 90 Sekunden gesperrt.</p>
<button id="hell">1 · Weiß messen</button><button id="dunkel">2 · Schwarz messen</button>
<p id="kal"></p><button id="standard">Standardwerte wiederherstellen</button></details></section>
<button id="kombi">Spur 2 · Schilder aus</button>
<p>Zum Umschalten App schließen. Nach einem Neustart sind beide Spurtasten ohne KI aktiv.</p>
<details id="bild"><summary>Kamera öffnen</summary><p>Unten siehst du die drei Bodensensoren und den Kamerawinkel. Bei fehlendem Bild erscheint ein Fadenkreuz. Öffne die Kamera entweder hier oder in der App.</p><img id="stream" style="width:100%;image-rendering:auto" alt="Kamerabild"></details>
<script>
let aktiv=false,alt='',letzte=0;
const el=id=>document.getElementById(id);
function sage(t){const u=new SpeechSynthesisUtterance(t);u.lang='de-DE';speechSynthesis.cancel();speechSynthesis.speak(u)}
el('ton').disabled=!('speechSynthesis' in window);
el('ton').onclick=()=>{aktiv=!aktiv;el('ton').textContent=aktiv?'Ton ausschalten':'Ton einschalten';if(aktiv){sage('Ton an');alt=''}else speechSynthesis.cancel()};
async function messen(pfad){
 try{const r=await fetch(pfad,{method:'POST',headers:{'X-QD003':'IR'}});if(!r.ok)throw Error()}catch{el('kal').textContent='App schließen und erneut versuchen'}
}
el('bild').ontoggle=()=>{if(el('bild').open)el('stream').src='http://'+location.hostname+':82/stream';else el('stream').removeAttribute('src')};
el('kombi').onclick=()=>messen('/kombi');
el('standard').onclick=()=>{if(confirm('Eigene Messwerte löschen?'))messen('/standard')};
el('hell').onclick=()=>messen('/hell');
el('dunkel').onclick=()=>messen('/dunkel');
el('test').onclick=async()=>{try{await fetch('/farbe',{method:'POST'})}catch{el('status').textContent='Verbindung prüfen'}};
async function tick(){try{const r=await fetch('/wert',{cache:'no-store'});let [s,t,ir,spur,kal,k,combo]=(await r.text()).split('\n');el('kombi').textContent='Spur 2 · Schilder '+(combo==='1'?'an':'aus');el('kombi').disabled=k==='0';el('standard').disabled=k==='0';el('kal').textContent=kal||'';el('hell').disabled=k!=='1'&&k!=='2';el('dunkel').disabled=k!=='2';el('ir').textContent=ir||'';el('spur').textContent=spur||'';el('status').textContent=s;el('tag').textContent=t||(s==='Farbtest läuft'?'Keine sichere Farbe':'Bereit');if(aktiv&&t&&t!==alt&&Date.now()-letzte>1400){sage(t);alt=t;letzte=Date.now()}if(!t)alt=''}catch{el('status').textContent='Keine Verbindung';el('tag').textContent='WLAN prüfen'}setTimeout(tick,400)}tick()
</script></html>)HTML";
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
  return httpd_resp_sendstr(r,seite);
}
static void anzeigeStart(){
  meldungen=xQueueCreate(1,sizeof(Meldung));
  httpd_handle_t h=nullptr;
  httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();
  cfg.lru_purge_enable=true;
  if(!meldungen||httpd_start(&h,&cfg)!=ESP_OK)return;
  for(auto pfad:{"/","/wert","/farbe","/hell","/dunkel","/kombi","/standard"}){
    httpd_uri_t u={};u.uri=pfad;u.method=(pfad[1] && pfad[1]!='w')?HTTP_POST:HTTP_GET;u.handler=anzeigen;
    httpd_register_uri_handler(h,&u);
  }
  Serial.println("Deutsche Anzeige bereit");
}
