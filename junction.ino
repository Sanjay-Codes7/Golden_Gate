#include <SPI.h>
#include <LoRa.h>
#include <TinyGPSPlus.h>
#include "mbedtls/md.h"
const char* KEY="change-this-demo-key";
const double JLAT=12.873000,JLNG=80.222000;          // set to your junction
const int NS[3]={25,26,27},EW[3]={32,33,4},BUZ=13;   // red,yellow,green
struct Amb{String id;uint32_t seq,seen;int crit,side;double dist;} a[2];
int cur=0; uint32_t since=0;                          // side with green: 0=NS, 1=EW
String sign(const String&m){uint8_t h[32];mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),(const uint8_t*)KEY,strlen(KEY),(const uint8_t*)m.c_str(),m.length(),h);
  char o[17];for(int i=0;i<8;i++)sprintf(o+2*i,"%02x",h[i]);return o;}
void light(const int*p,int c){for(int i=0;i<3;i++)digitalWrite(p[i],i==c);}
void change(int to){if(to==cur)return;light(cur?EW:NS,1);delay(3000);light(cur?EW:NS,0);delay(2000);
  cur=to;light(cur?EW:NS,2);since=millis();}
void receive(){if(!LoRa.parsePacket())return;String s;while(LoRa.available())s+=(char)LoRa.read();
  int k=s.lastIndexOf(',');if(k<0||sign(s.substring(0,k))!=s.substring(k+1))return;
  char id[8];unsigned long q;int c;double la,lo,crs;
  if(sscanf(s.c_str(),"%7[^,],%lu,%d,%lf,%lf,%lf",id,&q,&c,&la,&lo,&crs)!=6)return;
  if(String(id)!="AMB1"&&String(id)!="AMB2")return;    // registered devices
  Amb&x=a[id[3]=='2'];if(q<=x.seq&&millis()-x.seen<30000)return;   // simple replay check
  double d=TinyGPSPlus::distanceBetween(la,lo,JLAT,JLNG);
  double to=TinyGPSPlus::courseTo(la,lo,JLAT,JLNG),diff=fabs(crs-to);if(diff>180)diff=360-diff;
  x={id,(uint32_t)q,millis(),c,(crs>45&&crs<135)||(crs>225&&crs<315),diff<60?d:1e9};
  Serial.printf("%s d=%.0f critical=%d\n",id,d,c);}
void setup(){Serial.begin(115200);for(int i=0;i<3;i++){pinMode(NS[i],OUTPUT);pinMode(EW[i],OUTPUT);}pinMode(BUZ,OUTPUT);
  LoRa.setPins(5,14,2);light(NS,2);light(EW,0);
  if(!LoRa.begin(866E6)){Serial.println("LoRa failed");while(1)delay(100);}}
void loop(){receive();
  Amb*b=nullptr;for(auto&x:a)if(x.seen&&millis()-x.seen<5000&&x.dist<300)
    if(!b||x.crit>b->crit||(x.crit==b->crit&&x.dist<b->dist))b=&x;
  digitalWrite(BUZ,b&&millis()%1000<200);
  if(b){if(millis()-since>5000)change(b->side);}
  else if(millis()-since>15000)change(!cur);           // normal cycle
}
