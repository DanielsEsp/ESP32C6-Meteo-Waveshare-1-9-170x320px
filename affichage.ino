

void affiche_icones() {

//                correspondence code WMO et affichage image icône
  switch (code) {
          case (0):
                if (jour == 1) { imageCourante = 0; } else { imageCourante = 12; }
                afficher_image();
                break;
          case (1):
                if (jour == 1) { imageCourante = 1; } else { imageCourante = 13; }
                afficher_image();
                break;
          case (2):
                if (jour == 1) { imageCourante = 2; } else { imageCourante = 14; }
                afficher_image();
                break;
          case (3):
                if (jour == 1) { imageCourante = 3; } else { imageCourante = 15; }
                afficher_image();
                break;
          case (49):
                imageCourante = 4;
                afficher_image();
                break;
          case (61):
                imageCourante = 5;
                afficher_image();
                break;
          case (65):
                imageCourante = 6;
                afficher_image();
                break;
          case (75):
                imageCourante = 7;
                afficher_image();
                break;
          case (77):
                imageCourante = 8;
                afficher_image();
                break;
          case (82):
                imageCourante = 9;
                afficher_image();
                break;
          case (86):
                imageCourante = 10;
                afficher_image();
                break;
          case (99):
                imageCourante = 11;
                afficher_image();
                break;
          default:
                imageCourante = 16;
                afficher_image();
                break;
               }

//    affiche couleur thermomètre selon température, icones humidite et vent
  if (temperature >= 33) { lcd.drawJpgFile(SPIFFS, IMAGES[22], 130, 2); }
  if (temperature < 33 && temperature >= 27 ) { lcd.drawJpgFile(SPIFFS, IMAGES[23], 130, 2); }
  if (temperature < 27 && temperature >= 10 ) { lcd.drawJpgFile(SPIFFS, IMAGES[24], 130, 2); }
  if (temperature < 10 && temperature >= 2 ) { lcd.drawJpgFile(SPIFFS, IMAGES[25], 130, 2); }
  if (temperature < 2) { lcd.drawJpgFile(SPIFFS, IMAGES[26], 130, 2); }
  lcd.drawJpgFile(SPIFFS, IMAGES[18], 140, 67);
  lcd.drawJpgFile(SPIFFS, IMAGES[19], 130, 114);

}


void afficher_image() {  //    affiche l'image de l'icône décodée
  
  if (!lcd.drawJpgFile(SPIFFS, IMAGES[imageCourante], 10, 0)) {
      Serial.printf("Échec du décodage de %s\n", IMAGES[imageCourante]);
  }
  lcd.drawRoundRect(10,0,107,107,3,TFT_DARKGREY); 
 
}


void affiche_datas() {

  lcd.setFont(&digits);
  snprintf(bufTemp, sizeof(bufTemp), "%5.1f", temperature);
  lcd.setCursor(183, 1); lcd.print(bufTemp);
  snprintf(bufRess, sizeof(bufRess), "%3d", (int)lroundf(ressenti));
  lcd.setCursor(223, 30); lcd.print(bufRess);
  snprintf(bufHum, sizeof(bufHum), "%3d", (unsigned)lroundf(humidite));
  lcd.setCursor(223, 70); lcd.print(bufHum);
  snprintf(bufVent, sizeof(bufVent), "%5.1f", "%5.1f", ventVitesse);
  lcd.setCursor(185, 120); lcd.print(bufVent);
  directionPointeur = (int)((ventDirection + 22.5f) / 45.0f) % 8;
  sprintf(buf_Direct, "Dir: %s", directionNom[directionPointeur]);
  lcd.setFont(&textes); lcd.setCursor(205, 148); 
  lcd.print("Direction "); lcd.print(directionNom[directionPointeur]);

  lcd.setFont(&unites); lcd.setCursor(290,   0); lcd.print("O");
  lcd.setFont(&textes); lcd.setCursor(300,   0); lcd.print("C");
  lcd.setFont(&unites); lcd.setCursor(290,  30); lcd.print("O");
  lcd.setFont(&textes); lcd.setCursor(300,  30); lcd.print("C");
  lcd.setFont(&unites); lcd.setCursor(290,  70); lcd.print("O");
  lcd.setFont(&textes); lcd.setCursor(297,  72); lcd.print("/");
  lcd.setFont(&unites); lcd.setCursor(305,  80); lcd.print("O");                      
  lcd.setFont(&textes); lcd.setCursor(280, 128); lcd.print("km/h");

//    affiche heure lever et coucher et en gras pour période valide
  lcd.drawJpgFile(SPIFFS, IMAGES[20], 0, 117);
  lcd.drawJpgFile(SPIFFS, IMAGES[21], 85, 117);
  if (jour == 1) {  
      lcd.setFont(&unitesBold);
      lcd.setCursor(38, 115); lcd.print(soleilLever.substring(11, 16));
   } else {
      lcd.setFont(&unites); 
      lcd.setCursor(38, 115); lcd.print(soleilLever.substring(11, 16));
   }  
  if (jour == 0) {  
      lcd.setFont(&unitesBold);
      lcd.setCursor(42, 148); lcd.print(soleilCoucher.substring(11, 16));
   } else {
      lcd.setFont(&unites); 
      lcd.setCursor(42, 148); lcd.print(soleilCoucher.substring(11, 16));
   } 

}


//
