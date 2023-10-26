#include <Arduino.h>
#include "variables.hpp"


// use of pointers to make calloc
capteur tabCapteur[10];

// All variables for configuration
int LOG_INTERVALL, TIMEOUT,
TEMP_AIR, MIN_TEMP_AIR, MAX_TEMP_AIR,
HYGR,     HYGR_MINT,    HYGR_MAXT,
PRESSURE, PRESSURE_MIN, PRESSURE_MAX,
FILE_MAX_SIZE;
bool boucler = true;