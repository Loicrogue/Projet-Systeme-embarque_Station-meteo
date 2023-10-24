#include <Arduino.h>

typedef struct capteur
{
    void* tab_donnee[7];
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

void loop()
{
    // code principal
}