#include <Arduino.h>

extern int LOG_INTERVALL;
extern int TIMEOUT;
extern int TEMP_AIR;
extern int MIN_TEMP_AIR;
extern int MAX_TEMP_AIR;
extern int HYGR;
extern int HYGR_MINT;
extern int HYGR_MAXT;
extern int PRESSURE;
extern int PRESSURE_MIN;
extern int PRESSURE_MAX;
extern int FILE_MAX_SIZE;
extern int VERSION;

String ChangerConfig(String name, int val);
