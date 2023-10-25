#include <Arduino.h>

// struct for capteur
typedef struct capteur
{
    void* tabDonnee[7];
    float moyenneInstantanee;
    int nombrebErreurs;
    bool defectueux;
    bool actif;
    byte port;
} capteur;

// use of pointers to make calloc
capteur* tabCapteur[10];

// All variables for configuration
int LOG_INTERVALL, TIMEOUT,
TEMP_AIR, MIN_TEMP_AIR, MAX_TEMP_AIR,
HYGR,     HYGR_MINT,    HYGR_MAXT,
PRESSURE, PRESSURE_MIN, PRESSURE_MAX,
FILE_MAX_SIZE;

byte modeActif;
