# StationMeteo
Projet bloc système embarqué A2 2023

## lecture

### Description  

Cette fonction permet de récupérer les informations de l'ensemble des capteurs actifs et fonctionnel.  
Attention, les moyennes instantanées du GPS et de l'heure sont à 0 en permanence.

### Syntaxe  

`lecture()`  

### Parmètre  

Aucun paramètre

### Renvoie  

Aucun renvoie

### Programme exemple

Ce programme effectue une seule lecture de l'ensemble des capteurs

```C++
#include <Arduino.h>
#include <RTClib.h>

#include "acquisition.hpp"

void setup() {
    Serial.begin(9600);
    Serial.println("Acquisition des données");    

    for (int i = 0; i < 10; i++) {
        tabCapteur[i] = (capteur*)calloc(1, sizeof(capteur));
    }
    tabCapteur[0]->actif = 1;
    tabCapteur[1]->actif = 1;
    tabCapteur[2]->actif = 0;
    tabCapteur[3]->actif = 1;
    tabCapteur[4]->actif = 1;
    tabCapteur[5]->actif = 1;

    tabCapteur[5]->port = A1;
    tabCapteur[3]->port = 5;
    tabCapteur[0]->port = 0x76;

    lecture();

    float data;

    for (int i = 0; i < 6; i++) {
        if (i == 1 || i == 2) {continue;}
        data = *(float*)tabCapteur[i]->tabDonnee[0];
        Serial.println(data);
    }
    DateTime date = *(DateTime*)tabCapteur[1]->tabDonnee[0];
    Serial.print(date.day());Serial.print("/");
    Serial.print(date.month());Serial.print("/");
    Serial.print(date.year());Serial.print("|");
    
    Serial.print(date.hour());Serial.print("/");
    Serial.print(date.minute());Serial.print("/");
    Serial.println(date.second());

    float* coords = (float*)tabCapteur[1]->tabDonnee[0];

    Serial.println(coords[0]);
    Serial.println(coords[1]);
}

void loop() {

}
```