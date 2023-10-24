#include <Arduino.h>
#include "changeMode.hpp"

#define BOUTON_ROUGE 2
#define BOUTON_VERT 3

int modeActif = -1; //0 = Std, 1 = Config, 2 = Eco, 3 = Maintenance

void changeMode(){
    static int initDone = 0;
    static int modePrecedent = 0;

    if(!initDone){ // Est-ce que le mode init est activé
        if(modeActif == -1){
            if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge appuyé, mode Config
                modeActif = 1;
            }
            else{ // Sinon mode standard et quitter le mode init
                modeActif = 0;
                initDone = 1;
            }
        }
        else{ // Pour quitter le mode Config et le mode Init
            modeActif = 0;
            initDone = 1;
        }
    }
    else{
        if(modeActif == 0){ // Si en mode Standard
            if(digitalRead(BOUTON_VERT) == HIGH){ // Si bouton Vert, mode Eco
                modeActif = 2;
            }
            else if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Maintenance
                modePrecedent = 0;
                modeActif = 3;
                Serial.println("Mode Maintenance");
            }
        }
        else if(modeActif == 2){ // Si en mode Eco
            if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Maintenance
                modePrecedent = 2;
                modeActif = 3;
                Serial.println("Mode Maintenance");
            }
            else if(digitalRead(BOUTON_VERT) == HIGH){ // Si bouton vert, mode Standard
                modeActif = 0;
            }
        }
        else if(modeActif == 3){ // Si en mode Maintenance
            if(digitalRead(BOUTON_ROUGE) == HIGH){ // Si bouton rouge, mode Standard
                if(modePrecedent == 0){
                    modeActif = 0;
                    Serial.println("Retour au mode précédent");
                }
                else
                    modeActif = 2;
                    Serial.println("Retour au mode précédent");
            }
        }
    }
}