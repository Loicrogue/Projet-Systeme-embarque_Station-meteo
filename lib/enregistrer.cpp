
#include <SdFat.h>
#include <Arduino.h>
#include <RTClib.h>

void enregistrer(capteur *tabCapteur){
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
  SdFat sd; 
  if (!sd.begin(4)) {
    Serial.println("La carte SD n'a pas été reconnue.");
  } 
  else {
    Serial.println("Carte SD reconnue");
    if(!sd.exists("Temperature_air")){
      sd.mkdir("Temperature_air");
    }
    if(!sd.exists("Humidite")){
      sd.mkdir("humidite");
    }
    if(!sd.exists("Pression")){
      sd.mkdir("Pression");
    }
    if(!sd.exists("Luminosite")){
      sd.mkdir("Luminosite");
    }
    int date_capteur[6]={year,month,day,hour,minute,second};
    float coordonnees[2]={lat,longi};
    String tab_ecrire[9];
    File data_TA,data_H,data_P,data_TE,data_CM,data_PF,data_FV; 
    data_TA.open("Temperature_air/mesures_temperatures.txt",FILE_WRITE);
    formater(date_capteur,coordonnees,temp,tab_ecrire)
    data_TA.println(tab_ecrire);
    data_TA.close();
    data_H.open("Humidite/mesures_humidite.txt",FILE_WRITE);
    formater(date_capteur,coordonnees,hum,tab_ecrire)
    data_H.println(tab_ecrire);
    data_H.close();
    data_P.open("Pression/mesures_pression.txt",FILE_WRITE);
    formater(date_capteur,coordonnees,press,tab_ecrire)
    data_P.println(tab_ecrire);
    data_P.close();
    data_TE.open("Luminosite/mesures_luminosite.txt",FILE_WRITE);
    formater(date_capteur,coordonnees,lumi,tab_ecrire)
    data_TE.println(tab_ecrire);
    data_TE.close();
  }
}
