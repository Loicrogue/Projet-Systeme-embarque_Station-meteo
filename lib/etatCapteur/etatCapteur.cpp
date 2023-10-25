#include <Arduino.h>
#include <Wire.h>
#include "variables.hpp"
#include "etatCapteur.hpp"


void etatCapteur(capteur *Tab_capteur)
{
    int taille = sizeof(Tab_capteur);
    for (int i = 0; i < taille; i++)
    {
        int test = 0;
        for (int j = 0; j < 2; j++)
        {
            Wire.beginTransmission(Tab_capteur[i].port); // Adresse du capteur I2C
            int result = Wire.endTransmission();
            if (Wire.getWireTimeoutFlag() || result != 0)
            {
                test++;
            }
        }
        if (test == 2)
        {
            Tab_capteur[i].defectueux = 1;
        }
        else
        {
            Tab_capteur[i].defectueux = 0;
        }
    }
}