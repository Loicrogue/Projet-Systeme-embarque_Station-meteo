#ifndef VARIABLES_H_
#define VARIABLES_H_

#include <Arduino.h>

typedef struct capteur
{
    void* tabDonnee[7];
    float moyenneInstantanee;
    int nombrebErreurs;
    bool defectueux;
    bool actif;
    byte port;
}capteur;

// use of pointers to make calloc
extern capteur tabCapteur[10];

// All variables for configuration
extern int LOG_INTERVALL, TIMEOUT,
TEMP_AIR, MIN_TEMP_AIR, MAX_TEMP_AIR,
HYGR,     HYGR_MINT,    HYGR_MAXT,
PRESSURE, PRESSURE_MIN, PRESSURE_MAX,
FILE_MAX_SIZE;
extern bool boucler;

#endif