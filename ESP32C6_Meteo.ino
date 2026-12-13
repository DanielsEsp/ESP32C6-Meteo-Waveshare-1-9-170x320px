



//        ESP32C6 Waveshare 170x320px - Démo tactile
//        USB CDC On Boot: "Enabled"
//        Flash Size: "8MB (64Mb)"
//        Partition Scheme: "8M with spiffs (3MB APP/1.5MB SPIFFS)"


#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Arduino.h>
#include <SPIFFS.h>
#include "ecran.h"
#include <U8g2lib.h>

// ── WiFi ─────────────────────────────────────────────────────
const char* WIFI_SSID     = "Bbox-E295749E-2,4GHz";
const char* WIFI_PASSWORD = "Mb&2427242711";

// ── Localisation ─────────────────────────────────────────────
const float LATITUDE   =  48.5734;
const float LONGITUDE  =   7.7521;
const char* VILLE      = "Strasbourg";
const char* TIMEZONE   = "Europe%2FParis";

const char* IMAGES[] = { "/0J.jpg", "/1J.jpg", "/2J.jpg", "/3J.jpg", "/49.jpg", "/61.jpg", "/65.jpg", "/75.jpg",
                         "/77.jpg", "/82.jpg", "/86.jpg", "/99.jpg", "/0N.jpg", "/1N.jpg", "/2N.jpg", "/3N.jpg",
                         "/no_code.jpg", "/thermo.jpg", "/humidi.jpg", "/vent.jpg", "/jour.jpg", "/nuit.jpg",
                         "/thermo_cani.jpg", "/thermo_chaud.jpg", "/thermo_vert.jpg", "/thermo_froid.jpg", "/thermo_givre.jpg"};
//                            33 et +            27 a 32                 26 a 10             2 a 9                1 a -           
const int NB_IMAGES = sizeof(IMAGES) / sizeof(IMAGES[0]); // format auto du tableau 
int imageCourante = NB_IMAGES - 1;                        // code jour + 12 pour nuit   
int imagePointeur = 0;

int code;
float temperature;
int ressenti;
int humidite;
float pression;
float ventVitesse;
int ventDirection;
const char* directionNom[] = {"N","N/E","E","S/E","S","S/O","O","N/O"};
int directionPointeur = 8;
int jour;
String  soleilLever;
String  soleilCoucher;
char bufTemp[8], bufRess[5], bufHum[4], bufVent[8], bufDirect[10];

// Police U8g2
static const lgfx::U8g2font digits(u8g2_font_freedoomr25_mn);
static const lgfx::U8g2font unites(u8g2_font_9x15_mr);
static const lgfx::U8g2font unitesBold(u8g2_font_9x15B_mr);
static const lgfx::U8g2font textes(u8g2_font_10x20_mr);


void setup() {

  Serial.begin(115200); Serial.println("Demarrage");

  ecranInit();
  ecranLuminosite(200);

  lcd.setTextColor(TFT_DARKGREY);

  if (!SPIFFS.begin(true)) {
      Serial.println("Erreur de montage SPIFFS");
      return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int tentative = 0;
  while (WiFi.status() != WL_CONNECTED && tentative < 40) {
    delay(500);
    Serial.print(",");
    tentative++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connecte ! IP: " + WiFi.localIP().toString());
  }

  requeteStream();  
  affiche_icones();
  affiche_datas();
  
}


void loop() {



}


//
