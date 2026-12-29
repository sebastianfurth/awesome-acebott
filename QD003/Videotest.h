#pragma once
// Nur im USB-Standtest. Nutzt denselben HTTP-Endpunkt wie das Telefon.
static std::atomic<bool> prueftVideo{false};
static void videoprobe(void*){
 WiFiClient check;
 check.setTimeout(2);
 if(check.connect(WiFi.softAPIP(),82,1500)){
  check.print("GET /stream HTTP/1.1\r\nHost: 192.168.4.1:82\r\nConnection: close\r\n\r\n");
  uint32_t t=millis();
  int ok=0;
  char* foto=(char*)malloc(10000);
  while(foto && check.connected() && millis()-t<11000 && ok<32){
    String line=check.readStringUntil('\n');
    if(!line.startsWith("Content-Length:")){delay(1);continue;}
    int n=line.substring(15).toInt();
    check.readStringUntil('\n');
    if(n<100||n>10000||check.readBytes(foto,n)!=n)break;
    uint8_t* d=(uint8_t*)foto;
    if(d[0]!=255||d[1]!=216||d[n-2]!=255||d[n-1]!=217)break;
    if(ok==4 && n<=8192){
      Serial.printf("\nFOTO %d\n",n);
      Serial.write(d,n);Serial.println();
    }
    ++ok;
  }
  free(foto);check.stop();
  Serial.printf("HTTP Video %d JPEG in %lu ms\n",ok,millis()-t);
 }else Serial.println("Videotest Verbindung fehlgeschlagen");
 prueftVideo=false;
 vTaskDelete(nullptr);
}
