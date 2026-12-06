#include <WiFi.h>
#include <PubSubClient.h>
#define BASE "sr26demo783/irrigacao/"
WiFiClient rede;
PubSubClient mqtt(rede);
bool ligada=false,automatico=true,pausa=false;
unsigned long inicio,fim,envio,tentativa;
int umidade;
// Mensagens de evento e contagem no relogio da placa.
String situacao(){
 String r=automatico?"AUTO | ":"MANUAL | ";
 if(ligada) return r+"Bomba ligada";
 if(pausa){
  unsigned long dt=millis()-fim;
  unsigned long segundos=dt>=120000?0:(120000-dt+999)/1000;
  r+="Pausa: "+String(segundos)+" s. ";
 }
 if(umidade>55) r+="Bloqueio por umidade acima de 55%.";
 else if(!pausa) r+="Bomba disponivel.";
 if(!automatico) r+=" Envie ON quando liberado.";
 return r;
}
void informar(String evento){
 String msg=evento+" | "+situacao();
 Serial.println(msg);
 if(mqtt.connected()){
  mqtt.publish(BASE "bomba/estado",ligada?"ON":"OFF");
  mqtt.publish(BASE "bomba/status",msg.c_str());
 }
}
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
 if(s=="AUTO"){
  automatico=true;
  if(umidade<35) bomba(true);
  informar("Controle automatico ativado");
 } else if(s=="ON"){
  automatico=false;
  if(ligada) informar("Ja estava ligada");
  else if(pausa || umidade>55) informar("ON bloqueado, sem agendamento");
  else {bomba(true); informar("ON executado");}
 } else if(s=="OFF"){
  automatico=false;
  if(ligada){bomba(false); informar("Desligada pelo usuario");}
  else informar("Ja estava desligada");
 } else informar("Comando invalido. Use ON, OFF ou AUTO");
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
 bool liberou=pausa && millis()-fim>=120000;
 if(liberou) pausa=false;
 if(ligada && (umidade>55 || millis()-inicio>=20000)){
  bomba(false);
  informar(umidade>55?"Desligada por umidade alta":"Desligada pelo limite de 20 s");
 }
 if(automatico && !ligada && !pausa && umidade<35){
  bomba(true);
  informar(liberou?"Pausa encerrada. Partida automatica":"Partida automatica por solo seco");
 } else if(liberou) informar("Pausa encerrada");
 if(!mqtt.connected() && !ligada && WiFi.status()==WL_CONNECTED && millis()-tentativa>=3000){
 tentativa=millis();
 if(mqtt.connect("sr26demo783")) mqtt.subscribe(BASE "bomba/comando");
 }
 mqtt.loop();
 if(millis()-envio>=1000){
 envio=millis();
 Serial.printf("Solo %d%% | Bomba %s | %s | MQTT %s | Pausa %s\n",umidade,ligada?"ON":"OFF",automatico?"AUTO":"MANUAL",mqtt.connected()?"online":"offline",pausa?"sim":"nao");
 mqtt.publish(BASE "bomba/status",situacao().c_str());
 mqtt.publish(BASE "solo/umidade",String(umidade).c_str());
 mqtt.publish(BASE "bomba/estado",ligada?"ON":"OFF");
 }
 delay(10);
}
