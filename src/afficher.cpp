#include <Arduino.h>
#include <RTClib.h>
#include <variables.hpp>
#include <SPI.h>
#include "afficher.hpp"

RTC_DS1307 rtc;
DateTime now;

float lat=45.790153;
float longi=4.8876909;
int temp=23;
int hum=60;

void afficher(){


now = rtc.now();


  int year = now.year();
  int month = now.month();
  int day = now.day();
  int hour = now.hour();
  int minute = now.minute();
  int second = now.second();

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





  Serial.println("\n");



  delay(1000); 
}



