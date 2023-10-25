#include <Arduino.h>
#include <Wire.h>
#include "variables.hpp"
#include "etatCapteur.hpp"


void etatCapteur(capteur *Tab_capteur)
{
    int taille = sizeof(Tab_capteur);

    //2 premiers en port I2C

    byte error, address;
    int nDevices;
    int Devices = 0;
    for(address = 8; address < 127; address++ ){
        Wire.beginTransmission(address);
        error = Wire.endTransmission();
 
        if (error == 0){
            Serial.print("I2C device found at address 0x");
            if (address < 16)
                Serial.print("0");
            Serial.print(address,HEX);
            Serial.println(" !");
 
            nDevices++;
        }
        else if (error == 4) {
            Serial.print("Unknow error at address 0x");
            if (address < 16)
                Serial.print("0");
            Serial.println(address,HEX);
        } 
    }
    if (nDevices == 0)
        Serial.println("No I2C devices found\n");
    else
        Serial.println("done\n");
    //fin

    for (int i = 2; i < taille; i++) //Capteurs généralistes
    {
        int test = 0;
        for (int j = 0; j < 2; j++)
        {
            Wire.beginTransmission(Tab_capteur[i].port);
            int result = Wire.endTransmission();
            if (Wire.getWireTimeoutFlag() || result != 0)
            {
                test++;
            }
        }
        if (test == 2)
        {
            Tab_capteur[i].defectueux = 1;
            if (i == 0)
            {
                //timerLed(1);
            }
            else if (i == 1)
            {
                //timerLed(2);
            }
            else
            {
                //timerLed(3);
            }
        }
    }
}