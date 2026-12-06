#include <WiFi.h>
#include <PubSubClient.h>
#define BASE "sr26demo783/irrigacao/"
WiFiClient rede;
PubSubClient mqtt(rede);
bool ligada=false,automatico=true,pausa=false;
unsigned long inicio,fim,envio,tentativa;
int umidade;
void bomba(bool ligar){
 if(ligar==ligada || (ligar && (pausa || umidade>55))) return;
 ligada=ligar;
 digitalWrite(26,ligar);
 if(ligar) inicio=millis();
 else {fim=millis(); pausa=true;}
 Serial.println(ligar?"Bomba ligada":"Bomba desligada");
}
void comando(char*,byte* dados,unsigned int n){
 String s;
 while(n--) s+=char(*dados++);
 s.trim(); s.toUpperCase();
 Serial.println("MQTT recebido: "+s);
 if(s=="AUTO") automatico=true;
 if(s=="OFF" || s=="ON"){automatico=false;bomba(s=="ON");}
 mqtt.publish(BASE "bomba/estado",ligada?"ON":"OFF");
}
void setup(){
 Serial.begin(115200);
 pinMode(26,OUTPUT);digitalWrite(26,LOW);
 WiFi.begin("Wokwi-GUEST","",6);
 mqtt.setServer("broker.hivemq.com",1883);
 mqtt.setCallback(comando);
}
void loop(){
 // Escala relativa do sensor simulado
 umidade=map(analogRead(34),0,4095,100,0);
 if(pausa && millis()-fim>=120000) pausa=false;
 if(ligada && (umidade>55 || millis()-inicio>=20000)) bomba(false);
 if(automatico && umidade<35) bomba(true);
 if(!mqtt.connected() && !ligada && WiFi.status()==WL_CONNECTED && millis()-tentativa>=3000){
 tentativa=millis();
 if(mqtt.connect("sr26demo783")) mqtt.subscribe(BASE "bomba/comando");
 }
 mqtt.loop();
 if(millis()-envio>=1000){
 envio=millis();
 Serial.printf("Solo %d%% | Bomba %s | %s | MQTT %s | Pausa %s\n",umidade,ligada?"ON":"OFF",automatico?"AUTO":"MANUAL",mqtt.connected()?"online":"offline",pausa?"sim":"nao");
 mqtt.publish(BASE "solo/umidade",String(umidade).c_str());
 mqtt.publish(BASE "bomba/estado",ligada?"ON":"OFF");
 }
 delay(10);
}
