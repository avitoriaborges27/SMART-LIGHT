#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include "secrets.h"
constexpr int PIR=27, LED=26;
WiFiClientSecure tls; PubSubClient mqtt(tls);
const char *SENSOR="smartlight/sensor",*LAMP="smartlight/lampada/estado",*MODE="smartlight/modo/estado",*TEMPO="smartlight/tempo/estado",*STATUS="smartlight/status",*EVENTS="smartlight/eventos";
const char *LC="smartlight/lampada/comando",*MC="smartlight/modo/comando",*TC="smartlight/tempo/comando";
String mode="AUTO"; bool motion=false,lamp=false; unsigned long count=0,lastMotion=0,absentAt=0,lastWifi=0,lastMqtt=0,lastReport=0; int seconds=30;
void publish(const char* topic,JsonDocument &d,bool retain=true){d["device"]=DEVICE_ID;char buf[512];serializeJson(d,buf,sizeof(buf));if(mqtt.connected())mqtt.publish(topic,buf,retain);}
void event(const char* text){JsonDocument d;d["text"]=text;publish(EVENTS,d,false);}
void lampState(const char* id=nullptr,bool accepted=true){JsonDocument d;d["on"]=lamp;if(id){d["id"]=id;d["accepted"]=accepted;}publish(LAMP,d);}
void modeState(const char* id=nullptr,bool accepted=true){JsonDocument d;d["mode"]=mode;if(id){d["id"]=id;d["accepted"]=accepted;}publish(MODE,d);}
void timeState(const char* id=nullptr,bool accepted=true){JsonDocument d;d["seconds"]=seconds;if(id){d["id"]=id;d["accepted"]=accepted;}publish(TEMPO,d);}
void sensorState(){JsonDocument d;d["motion"]=motion;d["count"]=count;unsigned long elapsed=millis()-absentAt;d["remaining"]=(mode=="AUTO"&&lamp&&!motion&&elapsed<(unsigned long)seconds*1000)?(unsigned long)seconds*1000-elapsed:0;publish(SENSOR,d);}
void setLamp(bool v){if(lamp==v)return;lamp=v;digitalWrite(LED,v?HIGH:LOW);lampState();event(v?"Lâmpada ligada":"Lâmpada desligada");}
void automation(){if(mode=="OFF")setLamp(false);else if(mode=="AUTO"){if(motion)setLamp(true);else if(lamp&&millis()-absentAt>=(unsigned long)seconds*1000)setLamp(false);}}
void callback(char* topic,byte* payload,unsigned int len){if(len>512)return;JsonDocument d;if(deserializeJson(d,payload,len))return;if(strcmp(d["device"]|"",DEVICE_ID)!=0)return;const char* id=d["id"]|"";if(!*id||strlen(id)>64)return;String t(topic);if(t==LC){bool ok=mode=="MANUAL"&&d["on"].is<bool>();if(ok)setLamp(d["on"].as<bool>());lampState(id,ok);}else if(t==MC){String v=d["mode"]|"";bool ok=v=="AUTO"||v=="MANUAL"||v=="OFF";if(ok){mode=v;absentAt=millis();automation();event("Modo alterado");}modeState(id,ok);}else if(t==TC){int v=d["seconds"]|0;bool ok=d["seconds"].is<int>()&&(v==10||v==30||v==60||v==120);if(ok){seconds=v;absentAt=millis();event("Tempo configurado");}timeState(id,ok);}sensorState();}
void network(){unsigned long n=millis();if(WiFi.status()!=WL_CONNECTED){if(n-lastWifi>=10000){lastWifi=n;WiFi.reconnect();}return;}if(mqtt.connected()){mqtt.loop();return;}if(n-lastMqtt<5000||time(nullptr)<1700000000||strlen(MQTT_CA)==0)return;lastMqtt=n;char will[128];snprintf(will,sizeof(will),"{\"device\":\"%s\",\"online\":false}",DEVICE_ID);String cid=String("smartlight-")+DEVICE_ID;if(mqtt.connect(cid.c_str(),MQTT_USER,MQTT_PASSWORD,STATUS,1,true,will)){mqtt.subscribe(LC,1);mqtt.subscribe(MC,1);mqtt.subscribe(TC,1);sensorState();lampState();modeState();timeState();JsonDocument d;d["online"]=true;publish(STATUS,d);event("ESP32 conectado");}}
void setup(){Serial.begin(115200);pinMode(PIR,INPUT);pinMode(LED,OUTPUT);digitalWrite(LED,LOW);WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);configTime(0,0,"pool.ntp.org","time.nist.gov");tls.setCACert(MQTT_CA);tls.setTimeout(2000);mqtt.setServer(MQTT_HOST,MQTT_PORT);mqtt.setCallback(callback);mqtt.setBufferSize(768);mqtt.setSocketTimeout(2);mqtt.setKeepAlive(15);absentAt=millis();}
void loop(){bool v=digitalRead(PIR)==HIGH;if(v!=motion){motion=v;if(v){count++;lastMotion=millis();}else absentAt=millis();event(v?"Movimento detectado":"Movimento não detectado");sensorState();}automation();network();if(millis()-lastReport>=1000){lastReport=millis();sensorState();}}
