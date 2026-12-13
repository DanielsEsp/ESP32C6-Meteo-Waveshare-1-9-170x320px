

void requeteStream() {
  
// ════════════════════════════════════════════════════════════
//  REQUÊTE API OPEN-METEO
// ════════════════════════════════════════════════════════════

  String url = "https://api.open-meteo.com/v1/forecast?";
         url += "latitude="   + String(LATITUDE,  4);
         url += "&longitude=" + String(LONGITUDE, 4);
         url += "&current=temperature_2m,apparent_temperature,"
                "relative_humidity_2m,wind_speed_10m,"
                "wind_direction_10m,surface_pressure,weather_code,is_day";
         url += "&daily=sunrise,sunset";
         url += "&forecast_days=1";
         url += "&timezone=" + String(TIMEZONE);

  HTTPClient http;
  http.begin(url);
  http.setTimeout(15000);
  int code_http = http.GET();
  if (code_http != 200) {
    Serial.printf("[HTTP] Erreur: %d\n", code_http);
    http.end();
  }

  String payload = http.getString();
  Serial.println(payload);
  // Stream& input;
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

JsonObject current = doc["current"];
           temperature = current["temperature_2m"];
           ressenti = current["apparent_temperature"];
           humidite = current["relative_humidity_2m"];
           ventVitesse = current["wind_speed_10m"];
           ventDirection = current["wind_direction_10m"];
           pression = current["surface_pressure"];
           code = current["weather_code"];
           jour = current["is_day"];
JsonObject daily = doc["daily"]; 
           soleilLever = String(daily["sunrise"][0]);
           soleilCoucher = String(daily["sunset"][0]);
  
  http.end();

}


//
