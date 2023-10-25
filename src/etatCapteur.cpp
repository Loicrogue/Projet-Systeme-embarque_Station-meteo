#include <Arduino.h>
#include <Wire.h>
#include <Variables.hpp>


void etatCapteur(capteur *capteur)
{
    for (int i = 0; i < (unsigned)sizeof(Tab_capteur); i++) //test pour chaque capteur
    {
        int test = 0;
        for (int j = 0; j < 2; j++) //Après 2 mesures en timeout, le capteur est signalé en erreur.
        {
            Wire.beginTransmission(capteur->port); // Adresse du capteur I2C
            int result = Wire.endTransmission();
            if (Wire.getWireTimeoutFlag()or result == 1)
            {
                test++;
            }
        }
        if (test == 2)
            {
                Tab_capteur[i]->defectueux = 1;
                Tab_capteur[i]->tab_donnee[i] = "NA"; // La donnée associée à un capteur ne répondant pas au bout de 30s sera “NA”
            }
    }    
}