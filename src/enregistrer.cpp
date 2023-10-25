
#include <SdFat.h>
#include <Arduino.h>


typedef struct capteur
{
    float* tab_donnee[7];
    float moyenne_instantanee;
    int Nb_erreur;
    bool defectueux;
    bool actif;
    byte port;
} capteur;

capteur *Tab_capteur[10];


void setup()
{
  Serial.begin(9600);
  for (int i = 0; i < 10; i++)
  {
      Tab_capteur[i] = (capteur *)calloc(1, sizeof(capteur));
  }
}


String formater(float tab[7]){
    String txt = (String)tab[0];
    for (int i =1;i<7; i++){
      txt =txt +";"+tab[i] ; 
    }
    return txt;
}
SdFat sd;

void loop() {
    float tab[7]={1.21,2.1,3.1,4.21,5.21,6.1,7.21};
  Serial.println(formater(tab));
    //permet de vérifier si la carte a bien été reconnue
    File data;
  if (!sd.begin(10)) {
    Serial.println("La carte SD n'a pas été reconnue.");
  } else {
      Serial.println("MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM");
      if(sd.open("a.txt", FILE_WRITE)){//si nous arrivons a vourir 
        data =sd.open("a.txt",FILE_WRITE);
        data.println(formater(tab));
        //Serial.println(sd.mkdir("dossier_test"));
        //Serial.println("dossier creee");
    }
  }
  data.close();
  delay(20);
}










