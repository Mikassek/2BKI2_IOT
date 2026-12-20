/*********************************************************************
TGI
Aufgabe: 52 Webseite mit Steuerelementen
*********************************************************************/

#include <WiFi.h>                //Einbinden der WiFi-Bibliothek
#include <ESPAsyncWebServer.h>   //Einbinden der Webserver-Bibliothek

#include <index_html.h>
#include <daten_html.h>
#include <steuerung_html.h>
#include <style_css.h>
#define POTI_PIN 34       // 
#define TOUCH_PIN 4       // T0 = GPIO4
#define BUILDIN_LED_2 3
#define BUILDIN_LED 2
volatile int touchWert = 0;
volatile int PotiWert ;
int rgbBlau = 0;
//int poti = analogRead(POTI_PIN);      // 0 ... 4095 (12 Bit)
//int touch = touchRead(TOUCH_PIN);     // kleiner Wert = Berührung
// const char *ssid = "AP_Lenovo";     // hier muss die Wifi-SSID stehen
// const char *passwort = "12345678";  // hier muss das Wifi-Passwort stehen

const char *ssid = "Wlan";     // hier muss die Wifi-SSID stehen
const char *passwort = "xxxx";  // hier muss das Wifi-Passwort stehen

AsyncWebServer server(80);      // Instanz der Klasse AsyncWebServer, Port 80

// Externe Funktion aus der ESP-Bibliothek deklarieren
extern "C" {
  uint8_t temprature_sens_read();
} 

int verbindeWifi(void);
int starteWebserver(void);
String processor(String var);
double abstandsmessungInCm(void);

void setup() {
  pinMode(BUILDIN_LED, OUTPUT);
  pinMode(BUILDIN_LED, OUTPUT);
  Serial.begin(9600);
  touchRead(TOUCH_PIN);  
  delay(100);
  verbindeWifi();

  starteWebserver();
}

void loop() {
  // erneuter Wifi-Verbindungsaufbau wenn keine Wifi-Verbindung besteht
  if ( WiFi.status() != WL_CONNECTED ) verbindeWifi();
 
  touchWert = touchRead(TOUCH_PIN);
  PotiWert = analogRead(POTI_PIN);

  Serial.printf("36:%4d 37:%4d 38:%4d 39:%4d 32:%4d 33:%4d 34:%4d 35:%4d\n",
  analogRead(36), analogRead(37), analogRead(38), analogRead(39),
  analogRead(32), analogRead(33), analogRead(34), analogRead(35));
  delay(200);

}

int verbindeWifi(void)
{  
  // WiFi.disconnect(true);  // löscht alte Verbindungsdaten
  // delay(1000); 
  // WiFi.mode(WIFI_STA);
  // delay(500);
  //WiFi.config(local_IP, gateway, subnet); // Falls statische IP gewünscht
  WiFi.begin(ssid, passwort); // WiFi-Verbindung herstellen
                              // warten bis Verbindung steht
  Serial.print("Verbinde ...");
  int count = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
      delay(100);
      Serial.print(".");
      count++;
      if (count > 30)
          return -1; // Falls 3 Sekunden kein Wifi -> ohne Wifi/Webserver weiter
  }
  Serial.print("\nVerbindung hergestellt.\nLokale IP-Adresse: ");
  Serial.println(WiFi.localIP());
  return 1;
}

int starteWebserver(void) {
  
  // Request auf Hompage des ESP32 (keine Unterseite) auf die Datei index.html
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "text/html", index_html); });
			  
  server.on("/index.html", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "text/html", index_html); });
			  
  // Request auf die Datei daten.html
  server.on("/daten.html", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "text/html", daten_html, processor); });
  
  // Request auf die Datei steuerung.html
  server.on("/steuerung.html", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "text/html", steuerung_html); });
			  
  // Request auf die Datei style.css
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->send(200, "text/css", style_css); });
			  
  // Meldung bei Anfrage auf nicht vorhandene Datei
  server.onNotFound([](AsyncWebServerRequest *request)
                      { request->send(404, "text/plain", "Seite nicht vorhanden!"); });

  //Hier werden die per POST-Request uebergebenen Argumente empfangen von steuerung.html
    server.on("/steuerung.html", HTTP_POST, [](AsyncWebServerRequest *request) {
       // request->send(204);  
        // LED steuern
        if (request->hasArg("led")){
            if(request->arg("led") == "1") digitalWrite(BUILDIN_LED, HIGH);
            else if(request->arg("led") == "0")  digitalWrite(BUILDIN_LED, LOW);
        }
         if (request->hasArg("led2")){
            if(request->arg("led2") == "1") digitalWrite(BUILDIN_LED_2, HIGH);
            else if(request->arg("led2") == "0")  digitalWrite(BUILDIN_LED_2, LOW);
        }
         if (request ->hasArg("RGB_blau")){
      int helligkeit = request->arg("RGB_blau").toInt();
      }
        request->send(204);
    });
  // Den Server starten mit der Methode begin()
  server.begin(); 
  return 1;
}

String processor(String var)
{
    //Serial.println("Aufruf Funktion prozessor mit   " + var);
    // Ersetzen der Platzhalter in daten.html

    if (var == "SYSTEMZEIT") {
        return String(millis()/1000);
        }
    else if (var == "TEMPERATUR") {
      double ESP_TempCelsius = ( temprature_sens_read() - 32 ) / 1.8;
      return String(ESP_TempCelsius);
    }
        else if (var == "POTI") {
    return String(PotiWert);
      }
          else if (var == "TOUCH") {
            return String(touchWert);
        }
    else
        return "-- Platzhalter nicht gefunden --";
}