#include <SPI.h>
#include <LoRa.h>
#include <TinyGPSPlus.h>
#include "mbedtls/md.h"
const char* KEY="change-this-demo-key";   // same on both boards; never publish a real key
TinyGPSPlus gps; uint32_t seq=0,last=0; bool active=false,critical=false,pe=1,pp=1;
String sign(const String&m){uint8_t h[32];mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),(const uint8_t*)KEY,strlen(KEY),(const uint8_t*)m.c_str(),m.length(),h);
  char o[17];for(int i=0;i<8;i++)sprintf(o+2*i,"%02x",h[i]);return o;}
void setup(){Serial.begin(115200);Serial2.begin(9600,SERIAL_8N1,16,17);
  pinMode(32,INPUT_PULLUP);pinMode(33,INPUT_PULLUP);LoRa.setPins(5,14,2);
  if(!LoRa.begin(866E6)){Serial.println("LoRa failed");while(1)delay(100);}}
void loop(){
  while(Serial2.available())gps.encode(Serial2.read());
  bool e=digitalRead(32),p=digitalRead(33);
  if(pe&&!e)active=!active; if(pp&&!p)critical=!critical; pe=e;pp=p;delay(30);
  if(active&&millis()-last>1000&&gps.location.isValid()&&gps.location.age()<3000){last=millis();
    String m="AMB1,"+String(++seq)+","+String(critical)+","+String(gps.location.lat(),6)+","+String(gps.location.lng(),6)+","+String(gps.course.deg(),0);
    LoRa.beginPacket();LoRa.print(m+","+sign(m));LoRa.endPacket();Serial.println(m);}
}
