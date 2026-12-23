#include <Adafruit_Sensor.h>
#include <DHT.h>
// dht sensor library from adafruit

#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>

#define DHTPIN 5     // Digital pin connected to the DHT sensor
#define DHTTYPE    DHT22     

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "ssid";
const char* password = "password";

WebServer server(80);


void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());
  server.on("/", handleRoot);            
  server.begin();  
}

String  html ="<h1>Starting</h1>";

float temps[21],hums[21];
void handleRoot() {
   html = "<meta http-equiv=refresh content=30>";
   
      html += "40<br><div style=\"display:inline-block; height:200px\"></div>0";
      for (int x=0;x < 20; x++) {
        float temp = temps[x];
        html += "<div style=\"display:inline-block; height:";
        html += String(5 * int(temp));
        html += "px; width: 10px; border: 1px solid white; background-color: green\"></div>";
      }
      
      html += "<br><h1>Temperature " + String(temps[20]) + " C </h1>";
      
      html += "100<br><div style=\"display:inline-block; height:200px\"></div>";
      for (int x=0;x < 20; x++) {
        html += "<div style=\"display:inline-block; height:";
        html += String(2 * int(hums[x]));
        html += "px; width: 10px; border: 1px solid white; background-color: blue\"></div>";
      }
      html += "<h1> Humidity "+ String(hums[20]) + "%</h1>\n";

  server.send(200, "text/html", html); 
}

void loop() {
    static int lastread = 0;
     
    if (millis() - lastread > 5 * 60 * 1000 || lastread==0) { // every 5 minutes
      lastread = millis();
       float temp = dht.readTemperature();
       float hum = dht.readHumidity();

      if (isnan(temp)) { 
        Serial.println("Failed to read from DHT sensor!");
        }
      else {    
        temps[20] = temp;
        hums[20] = hum;
        //scroll circular buffers
        for (int x=0;x < 20; x++) {
          temps[x] = temps[x+1];
          hums[x] = hums[x+1];
        }
      }
    }    
  server.handleClient();   
}
