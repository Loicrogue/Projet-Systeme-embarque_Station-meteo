#include <Arduino.h>
#include <RTClib.h>
#include <variables.hpp>
#include <SPI.h>
#include "afficher.hpp"




void afficher(capteur *tab_Capteur){

  RTC_DS1307 rtc;
  DateTime date_time;


  float pression;
  float lat;
  float longi;
  float temp;
  float hum;
  float lumi;


  press=tab_Capteur[0].moyenneInstantanee;
  hum=tab_Capteur[3].moyenneInstantanee;
  temp=tab_Capteur[5].moyenneInstantanee;
  lat=tab_Capteur[2][0].moyenneInstantanee;
  longi=tab_Capteur[2][1].moyenneInstantanee;
  lumi=tab_Capteur[4].moyenneInstantanee;
  date_time=tab_Capteur[1].tabDonnee[0];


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

  Serial.println("latitude: "+ (String)lat);
  Serial.println("longitude: "+ (String)longi);
  Serial.println("Temperature: "+(String)temp +"°C");
  Serial.println("Humidite: "+(String)hum +"%");
  Serial.println("Luminosite: "+(String)lumi +" lux");
  Serial.println("---");

  for(int i = 0; i <6;i++){
    if (((tab_Capteur[i]).defectueux) == true){
      Serial.println("Capteur "+tab_Capteur[i]+" hors ligne")
    }


  }
  Serial.println("---")


  delay(1000); 
}



