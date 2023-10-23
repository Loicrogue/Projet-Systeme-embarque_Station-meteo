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
    if ((val<0) || (val>1)){
        return "OUT OF RANGE";
    }
    else{
    TEMP_AIR=val;
    return name;
    }

}
else if (name=="MIN_TEMP_AIR"){
    if ((val<-40) || (val>85)){
        return "OUT OF RANGE";
    }
    else{
    MIN_TEMP_AIR=val;
    return name;
    }

}
else if (name=="MAX_TEMP_AIR"){
    if ((val<-40) || (val>85)){
        return "OUT OF RANGE";
    }
    else{
    MAX_TEMP_AIR=val;
    return name;
    }

}
else if (name=="HYGR"){
    if ((val<0) || (val>1)){
        return "OUT OF RANGE";
    }
    else{
    HYGR=val;
    return name;
    }

}
else if (name=="HYGR_MINT"){
    if ((val<-40) || (val>85)){
        return "OUT OF RANGE";
    }
    else{
    HYGR_MINT=val;
    return name;
    }

}
else if (name=="HYGR_MAXT"){
    if ((val<-40) || (val>85)){
        return "OUT OF RANGE";
    }
    else{
    HYGR_MAXT=val;
    return name;
    }

}
else if (name=="PRESSURE"){
    if ((val<0) || (val>1)){
        return "OUT OF RANGE";
    }
    else{
    PRESSURE=val;
    return name;
    }

}
else if (name=="PRESSURE_MIN"){
    if ((val<300) || (val>1100)){
        return "OUT OF RANGE";
    }
    else{
    PRESSURE_MIN=val;
    return name;
    }

}
else if (name=="PRESSURE_MAX"){
    if ((val<300) || (val>1100)){
        return "OUT OF RANGE";
    }
    else{
    PRESSURE_MAX=val;
    return name;
    }

}
else if (name=="FILE_MAX_SIZE"){
    FILE_MAX_SIZE=val;
    return name;

}
else if (name=="RESET"){
    LOG_INTERVALL=10;
    TIMEOUT=30;
    TEMP_AIR=1;
    MIN_TEMP_AIR=-10;
    MAX_TEMP_AIR=60;
    HYGR=1;
    HYGR_MINT=0;
    HYGR_MAXT=50;
    PRESSURE=1;
    PRESSURE_MIN=850;
    PRESSURE_MAX=1080;
    FILE_MAX_SIZE=4096;
    return name;
}
return "ERROR";
}