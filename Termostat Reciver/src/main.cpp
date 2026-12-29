#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* SSID = "Urs";
const char* PASSWORD = "urs20192018";

ESP8266WebServer server(80);
float latestTemp = 0.0;
bool command = 0;
unsigned long lastCommandTime = 0;

void handleTemp() {
  if (!server.hasArg("plain")) {
    server.send(400, "text/plain", "Missing body");
    return;
  }

  lastCommandTime = millis();

  if(server.arg("plain") == "true"){
    command = 1;
  }else{
    if(server.arg("plain") == "false"){ 
      command = 0;
    }
  }
  Serial.println(command);
  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  server.on("/temp", HTTP_POST, handleTemp);
  server.begin();
}

void loop() {
  if((millis() - lastCommandTime > 15000) && command != 0){ //vezi lastSend pe server
    command = 0;
    Serial.println("nu a mai fost primita comanda de 15 sec, deci se opreste centrala");
  }
  server.handleClient();
}
