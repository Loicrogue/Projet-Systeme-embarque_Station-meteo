#include <Arduino.h>

typedef struct capteur
{
    float* tab_donnee[7];
    float moyenne_instantanee;
    int Nb_erreur;
    bool defectueux;
    bool actif;
    byte port;
}capteur;

capteur *Tab_capteur[10];