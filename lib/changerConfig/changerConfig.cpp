#include <Arduino.h>
#include "changerConfig.hpp"
#include "variables.hpp"

String changerConfig(String name, int val){
    if (name==F("LOG_INTERVALL")){
        LOG_INTERVALL=val;
        return name+"="+(String)val;

    }
    else if (name==F("TIMEOUT")){
        TIMEOUT=val;
        return name+"="+(String)val;

    }
    else if (name==F("TEMP_AIR")){
        if ((val<0) || (val>1)){
            return F("OUT OF RANGE");
        }
        else{
        TEMP_AIR=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("MIN_TEMP_AIR")){
        if ((val<-40) || (val>85)){
            return F("OUT OF RANGE");
        }
        else{
        MIN_TEMP_AIR=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("MAX_TEMP_AIR")){
        if ((val<-40) || (val>85)){
            return F("OUT OF RANGE");
        }
        else{
        MAX_TEMP_AIR=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("HYGR")){
        if ((val<0) || (val>1)){
            return F("OUT OF RANGE");
        }
        else{
        HYGR=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("HYGR_MINT")){
        if ((val<-40) || (val>85)){
            return F("OUT OF RANGE");
        }
        else{
        HYGR_MINT=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("HYGR_MAXT")){
        if ((val<-40) || (val>85)){
            return F("OUT OF RANGE");
        }
        else{
        HYGR_MAXT=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("PRESSURE")){
        if ((val<0) || (val>1)){
            return F("OUT OF RANGE");
        }
        else{
        PRESSURE=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("PRESSURE_MIN")){
        if ((val<300) || (val>1100)){
            return F("OUT OF RANGE");
        }
        else{
        PRESSURE_MIN=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("PRESSURE_MAX")){
        if ((val<300) || (val>1100)){
            return F("OUT OF RANGE");
        }
        else{
        PRESSURE_MAX=val;
        return name+"="+(String)val;
        }

    }
    else if (name==F("FILE_MAX_SIZE")){
        FILE_MAX_SIZE=val;
        return name+"="+(String)val;

    }
    else if (name==F("RESET")){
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