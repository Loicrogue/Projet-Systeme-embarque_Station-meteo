#include <Arduino.h>
#include "changeMode.hpp"

#define BOUTON_ROUGE 2
#define BOUTON_VERT 3

int modeActif = 0; //0 = Std, 1 = Config, 2 = Eco, 3 = Maintenance

void changeMode() { // Passe d'un mode à l'autre
    static int initDone = 0;
    static int modePrecedent = 0;

    if(!initDone){ // Est-ce que le mode init est activé
        if(modeActif == 0){
            if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge appuyé, mode Config
                modeActif = 1;
            }
            else{ // Sinon mode standard et quitter le mode init
                initDone = 1;
            }
            return;
        }
        if(digitalRead(BOUTON_ROUGE) == HIGH){ // Pour quitter le mode Config et le mode Init
            initDone = 1;
            modeActif = 0;
            return;
        }
    }
    if(modeActif == 0){ // Si en mode Standard
        if(digitalRead(BOUTON_VERT) == HIGH){ // Si bouton Vert, mode Eco
            modeActif = 2;
        }
        else if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Maintenance
            modePrecedent = 0;
            modeActif = 3;
            Serial.println(F("Mode Maintenance"));
        }
    }
    else if(modeActif == 2){ // Si en mode Eco
        if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Maintenance
             modePrecedent = 2;
            modeActif = 3;
            Serial.println(F("Mode Maintenance"));
        }
        else if(digitalRead(BOUTON_VERT) == HIGH){ // Si bouton vert, mode Standard
            modeActif = 0;
        }
    }
    else if(modeActif == 3){ // Si en mode Maintenance
        if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Standard
            if(modePrecedent == 0){
                modeActif = 0;
                Serial.println(F("Retour au mode Standard"));
            }
            else{
                modeActif = 2;
                Serial.println(F("Retour au mode Économique"));
            }
        }
    }
}