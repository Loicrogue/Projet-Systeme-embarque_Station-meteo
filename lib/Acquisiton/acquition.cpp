#include "acquisition.hpp"

/*

index of sensors :
I2Cs
0: Pressure/Temperature
1: RTC
Serial
2: GPS
3: Humidity/Temperature
Analog
4: Photo-resistance
Auxiliary output
5: Temperature from (Pressure and Humidity)
Unknown connection
6: water temp
7: water flow
8: particle
9: ~~~

*/

RTC_DS1307 RTC;
Adafruit_BMP280 bmp;

SoftwareSerial GPS(7, 8);
DHT dht11(5, DHT11); // Humidity & temperature

unsigned long watchdog;


int readGPS() {
    while (tabCapteur[2].actif && !GPS.available() && watchdog > millis()) {yield();} // wait for char to get
    return GPS.read();
}

int lecture(){
    static byte lastmesure = 0;

    // I2Cs sensors
    // RTC
    free(tabCapteur[1].tabDonnee[lastmesure]);
    tabCapteur[1].tabDonnee[lastmesure] = calloc(1, sizeof(DateTime));

    if (tabCapteur[1].actif && !tabCapteur[1].defectueux) {
        
        if (RTC.now().year() == 0) {
            timerLed(4);
        } else {
            *(DateTime*)tabCapteur[1].tabDonnee[lastmesure] = RTC.now();
        }
    }

    // Pressure
    free(tabCapteur[0].tabDonnee[lastmesure]);
    tabCapteur[0].tabDonnee[lastmesure] = calloc(1, sizeof(float));

    if (tabCapteur[0].actif && !tabCapteur[0].defectueux) {
        
        if (PRESSURE_MIN > bmp.readPressure()/100 || bmp.readPressure()/100 > PRESSURE_MAX) {
            timerLed(4);
        } else {
            *(float*)tabCapteur[0].tabDonnee[lastmesure] = bmp.readPressure()/100; 
        }
    }

    //---

    // Serial sensors
    // GPS
    free(tabCapteur[2].tabDonnee[lastmesure]);
    tabCapteur[2].tabDonnee[lastmesure] = calloc(2, sizeof(float));
    float* coordonnee = (float*)tabCapteur[2].tabDonnee[lastmesure];

    watchdog = millis() + 10000;
    byte buffer = 0;
    char values[5];
    char latitude[16];
    char longitude[16];
    byte commaCounter = 0;
    char caractere;
    // on attend essaie pendant 10 secondes de récupérer la variable de la position
    while (tabCapteur[2].actif && watchdog > millis()) {
        // attente du début de variable $
        while (GPS.read() != 36 && watchdog > millis()) {yield();} // (char)36 <=> $
        for (int i = 0; i < 5; i++) {
            values[i] = readGPS();
        }
        Serial.write(values, 5);
        if ((String)values == F("GPRMC")) {
            break;
        }
    }

    // Une fois la variable trouvée, on vérfie on décale sur la latitude
    caractere = readGPS();
    
    while (tabCapteur[2].actif && commaCounter < 3 && watchdog > millis()) {
        if (caractere == ',') {commaCounter++;}
        caractere = readGPS();
    }
    
    // On vérfie que la latitude existe
    latitude[buffer] = caractere;
    if (tabCapteur[2].actif && latitude[0] != ',') {
        while (latitude[buffer++] != ',' && watchdog > millis()) {
            latitude[buffer] = readGPS();
        }
        latitude[buffer-1] = '\0';
        if (atof(latitude) == 0) {
            timerLed(4);
        } else {
            coordonnee[0] = atof(latitude);
        }

        // je retire l'unité
        for (int i = 0; i <2; i++) {
            readGPS();
        }

        // On récupère la valeur de la longitude
        buffer = 0;
        longitude[buffer] = readGPS();

        
        while (longitude[buffer++] != ',' && watchdog > millis()) {
            longitude[buffer] = readGPS();
        }
        longitude[buffer-1] = '\0';
        if (atof(longitude) == 0) {
            timerLed(4);
        } else {
            coordonnee[1] = atof(longitude);
        }
    }
    // ---

    // Humidity
    free(tabCapteur[3].tabDonnee[lastmesure]);
    tabCapteur[3].tabDonnee[lastmesure] = calloc(1, sizeof(float));

    if (tabCapteur[3].actif && !tabCapteur[3].defectueux) {
        dht11.begin();
        if (HYGR_MINT > dht11.readHumidity()/100 || dht11.readHumidity()/100 > HYGR_MAXT) {
            timerLed(4);
        } else {
            *(float*)tabCapteur[3].tabDonnee[lastmesure] = dht11.readHumidity();
            //Serial.print('\n');
            //Serial.println(*(float*)tabCapteur[3].tabDonnee[lastmesure]);
        }
    }

    // temperature
    free(tabCapteur[5].tabDonnee[lastmesure]);
    float* temperature = (float*)calloc(1, sizeof(float));
    tabCapteur[5].tabDonnee[lastmesure] = temperature;

    // There are 2 sensors to get temperature, so we make the average from both
    const bool capteur1 = tabCapteur[3].actif && !tabCapteur[3].defectueux && tabCapteur[5].actif;
    const bool capteur2 = tabCapteur[1].actif && !tabCapteur[1].defectueux && tabCapteur[5].actif;

    if (capteur1 && capteur2) {
        *temperature = (bmp.readTemperature() + dht11.readTemperature()) / 2;
    } else if (capteur1) {
        *temperature = dht11.readTemperature();
    } else if (capteur2) {
        *temperature = bmp.readTemperature();
    }
    if (MIN_TEMP_AIR > *temperature || *temperature > MAX_TEMP_AIR) {
        *temperature = 0.0;
        timerLed(4);
    }

    // Photo-res
    free(tabCapteur[4].tabDonnee[lastmesure]);
    tabCapteur[4].tabDonnee[lastmesure] = calloc(1, sizeof(float));
    float* lux = (float*)tabCapteur[4].tabDonnee[lastmesure];
    

    if (tabCapteur[4].actif && !tabCapteur[4].defectueux) {
        float U = 5;
        float Um;
        Um = 5.0 - map(analogRead(tabCapteur[4].port), 0, 1023, 0, 5);
        *lux = (float)pow(10.0, -1.2059*log10(U * 103.0/ Um - 103.0)+5.8904) / 10;
    }

    if (lastmesure++ > 5) {
        lastmesure = 0;
    }
    return lastmesure;
}