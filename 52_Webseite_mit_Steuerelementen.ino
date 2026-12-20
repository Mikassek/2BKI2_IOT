/*********************************************************************
TGI
Aufgabe: 52 Webseite mit Steuerelementen
*********************************************************************/

#include <WiFi.h>                //Einbinden der WiFi-Bibliothek
#include <ESPAsyncWebServer.h>   //Einbinden der Webserver-Bibliothek
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <index_html.h>
#include <daten_html.h>
#include <steuerung_html.h>
#include <style_css.h>
#define POTI_PIN 34       //
#define TOUCH_PIN 4       // T0 = GPIO4
#define LED_ROT 19
#define LED_BLAU 18
#define RGB_ROT 13
#define RGB_GRUEN 5
#define RGB_BLAU 23
Adafruit_SSD1306 display(128, 64, &Wire, -1);

volatile int touchWert = 0;
volatile int PotiWert ;
int rgbRot = 0;
int rgbGruen = 0;
int rgbBlau = 0;
String nachricht = "";
bool neueNachricht = false;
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
void zeigeNachricht(String text);

void setup() {
  pinMode(LED_ROT, OUTPUT);
  pinMode(LED_BLAU, OUTPUT);
  pinMode(RGB_ROT, OUTPUT);
  pinMode(RGB_GRUEN, OUTPUT);
  pinMode(RGB_BLAU, OUTPUT);
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  zeigeNachricht("Warte...");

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

  analogWrite(RGB_ROT, rgbRot);
  analogWrite(RGB_GRUEN, rgbGruen);
  analogWrite(RGB_BLAU, rgbBlau);

  if (neueNachricht == true) {
    zeigeNachricht(nachricht);
    neueNachricht = false;
  }

  Serial.printf("36:%4d 37:%4d 38:%4d 39:%4d 32:%4d 33:%4d 34:%4d 35:%4d\n",
  analogRead(36), analogRead(37), analogRead(38), analogRead(39),
  analogRead(32), analogRead(33), analogRead(34), analogRead(35));
  delay(200);

}

void zeigeNachricht(String text)
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(text);
  display.display();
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
        // LED steuern
        if (request->hasArg("led_rot")){
            if(request->arg("led_rot") == "1") digitalWrite(LED_ROT, HIGH);
            else if(request->arg("led_rot") == "0")  digitalWrite(LED_ROT, LOW);
        }
         if (request->hasArg("led_blau")){
            if(request->arg("led_blau") == "1") digitalWrite(LED_BLAU, HIGH);
            else if(request->arg("led_blau") == "0")  digitalWrite(LED_BLAU, LOW);
        }
         if (request->hasArg("rgb_rot")){
            rgbRot = request->arg("rgb_rot").toInt();
        }
        if (request->hasArg("rgb_gruen")){
            rgbGruen = request->arg("rgb_gruen").toInt();
        }
        if (request->hasArg("rgb_blau")){
            rgbBlau = request->arg("rgb_blau").toInt();
        }
         if (request->hasArg("nachricht")){
            nachricht = request->arg("nachricht");
            neueNachricht = true;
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
