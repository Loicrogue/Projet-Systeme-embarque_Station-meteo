#include <Arduino.h>
#include <RTClib.h>
#include <variables.hpp>
#include <SPI.h>
#include "afficher.hpp"




void afficher(capteur *tabCapteur){
  DateTime date_time;


  float press;
  float lat;
  float longi;
  float temp;
  float hum;
  float lumi;


  press=tabCapteur[0].moyenneInstantanee;
  hum=tabCapteur[3].moyenneInstantanee;
  temp=tabCapteur[5].moyenneInstantanee;
  lat=((float*)tabCapteur[2].tabDonnee[0])[0];
  longi=((float*)tabCapteur[2].tabDonnee[0])[1];
  lumi=tabCapteur[4].moyenneInstantanee;
  date_time=*(DateTime*)tabCapteur[1].tabDonnee[0];


  int year = date_time.year();
  int month = date_time.month();
  int day = date_time.day();
  int hour = date_time.hour();
  int minute = date_time.minute();
  int second = date_time.second();


  Serial.print(year);
  Serial.print(':');
  Serial.print(month);
  Serial.print(':');
  Serial.print(day);
  Serial.print('|');
  Serial.print(hour);
  Serial.print(':');
  Serial.print(minute);
  Serial.print(':');
  Serial.print(second);
  Serial.println("\n");

  Serial.println("latitude: "+ (String)lat + "N");
  Serial.println("longitude: "+ (String)longi + "E");
  Serial.println("Pression: "+ (String)press + "hPA");
  Serial.println("Temperature: "+(String)temp +"°C");
  Serial.println("Humidite: "+(String)hum +"%");
  Serial.println("Luminosite: "+(String)lumi +" lux");
  Serial.println("---");

  for(int i = 0; i <6;i++){
    if (tabCapteur[i].defectueux == true){
      String nomCapteur;
      switch (i) {
        case 0:
          nomCapteur = "de Pression";
          break;
        case 1:
          nomCapteur = "RTC";
          break;
        case 2:
          nomCapteur = "GPS";
          break;
        case 3:
          nomCapteur = "d'Humidite";
          break;
        case 4:
          nomCapteur = "de Luminosite";
          break;
        case 5:
          nomCapteur = "de Temperature";
          break;
      }
      Serial.println("Capteur "+nomCapteur+" hors ligne");
    }


  }
  Serial.println("---");
}



