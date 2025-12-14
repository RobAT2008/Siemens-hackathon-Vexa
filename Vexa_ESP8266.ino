#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "SensorHub";
const char* pass = "@Cisc#2023!";

ESP8266WebServer server(80);
String latestJSON = "{}";

void setup() {
  Serial.begin(9600);


  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());  

  server.on("/data", []() {
    server.sendHeader("Access-Control-Allow-Origin", "*"); 
    server.send(200, "application/json", latestJSON);
  });

  server.begin();
  Serial.println("HTTP server started on port 80");
  Serial.println("Waiting for sensor data from Arduino...");
}

void loop() {
  server.handleClient();

  if (Serial.available()) {
    String incoming = Serial.readStringUntil('\n');
    incoming.trim(); 

    if (incoming.startsWith("{") && incoming.endsWith("}")) {
      latestJSON = incoming;
      Serial.print("Received: ");
      Serial.println(incoming);
    }
  }
}

