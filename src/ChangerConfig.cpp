#include <Arduino.h>

int LOG_INTERVALL;
int TIMEOUT;
int TEMP_AIR;
int MIN_TEMP_AIR;
int MAX_TEMP_AIR;
int HYGR;
int HYGR_MINT;
int HYGR_MAXT;
int PRESSURE;
int PRESSURE_MIN;
int PRESSURE_MAX;
int FILE_MAX_SIZE;
int VERSION;

String ChangerConfig(String name, int val){


if (name=="LOG_INTERVALL"){
    LOG_INTERVALL=val;
    return name;

}
else if (name=="TIMEOUT"){
    TIMEOUT=val;
    return name;

}
else if (name=="TEMP_AIR"){
    TEMP_AIR=val;
    return name;

}
else if (name=="MIN_TEMP_AIR"){
    MIN_TEMP_AIR=val;
    return name;

}
else if (name=="MAX_TEMP_AIR"){
    MAX_TEMP_AIR=val;
    return name;

}
else if (name=="HYGR"){
    HYGR=val;
    return name;

}
else if (name=="HYGR_MINT"){
    HYGR_MINT=val;
    return name;

}
else if (name=="HYGR_MAXT"){
    HYGR_MAXT=val;
    return name;

}
else if (name=="PRESSURE"){
    PRESSURE=val;
    return name;

}
else if (name=="PRESSURE_MIN"){
    PRESSURE_MIN=val;
    return name;

}
else if (name=="PRESSURE_MAX"){
    PRESSURE_MAX=val;
    return name;

}
else if (name=="FILE_MAX_SIZE"){
    FILE_MAX_SIZE=val;
    return name;

}
return "ERROR";
}