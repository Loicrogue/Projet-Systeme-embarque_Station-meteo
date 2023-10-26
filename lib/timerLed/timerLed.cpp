#include <Arduino.h>
#include "timerLed.hpp"
#include "variables.hpp"

bool plusLong = false;

int couleur1[3];
int couleur2[3];

void timerLed(int codeErreur){
    boucler = false;

    pinMode(11, OUTPUT); // Bleu
    pinMode(10, OUTPUT); // Rouge
    pinMode(9, OUTPUT); // Vert
    cli();

    TCCR0A = 0;
    TCCR0B = 0;

    TCCR0B |= B00000101;

    TIMSK0 |= B00000010;

    OCR0A = 255;
    sei();

    if(codeErreur == 1){ // Erreur d'accès à l'Horloge RTC
        couleur1[0] = 255;
        couleur1[1] = 0;    // Rouge
        couleur1[2] = 0;

        couleur2[0] = 0;
        couleur2[1] = 0;    // Bleu
        couleur2[2] = 255   ;
    }
    else if(codeErreur == 2){ // Erreur d'accès aux données du GPS
        couleur1[0] = 255;
        couleur1[1] = 0;    // Rouge
        couleur1[2] = 0;

        couleur2[0] = 255;
        couleur2[1] = 50;   // Jaune
        couleur2[2] = 0;
    }
    else if(codeErreur == 3){ // Erreur accès aux données d’un capteur
        couleur1[0] = 255;
        couleur1[1] = 0;    // Rouge
        couleur1[2] = 0;

        couleur2[0] = 0;
        couleur2[1] = 255;  // Vert
        couleur2[2] = 0;
    }
    else if(codeErreur == 4){ // Données reçues d’un capteur incohérentes - vérification matérielle requise
        plusLong = true;

        couleur1[0] = 0;
        couleur1[1] = 255; // Vert (+ long)
        couleur1[2] = 0;

        couleur2[0] = 255;
        couleur2[1] = 0;    // Rouge
        couleur2[2] = 0;
    }
    else if(codeErreur == 5){ // Carte SD pleine
        couleur1[0] = 255;
        couleur1[1] = 0;    // Rouge
        couleur1[2] = 0;

        couleur2[0] = 255;
        couleur2[1] = 50;   // Blanc
        couleur2[2] = 50;
    }
    else if(codeErreur == 6){ // Erreur d’accès ou d’écriture sur la carte SD
        plusLong = true;

        couleur1[0] = 255;
        couleur1[1] = 50;   // Blanc (+ long)
        couleur1[2] = 50;

        couleur2[0] = 255;
        couleur2[1] = 0;    // Rouge
        couleur2[2] = 0;
    }

}

ISR(TIMER0_COMPA_vect){
    static int compteur = 0; 
    static bool interrupteur = false;
    if(plusLong){
        if(interrupteur){
            if(compteur++ < 30){return;}
            compteur = 0;
        }
        else{
            if(compteur++ < 60){return;}
            compteur = 0;
        }
    }
    else{
        if(compteur++ < 30){return;}
        compteur = 0;
    }
    TCNT0 = 0;

    if(interrupteur){
        analogWrite(10, couleur1[0]);
        analogWrite(9, couleur1[1]);
        analogWrite(11, couleur1[2]);
        interrupteur=!interrupteur;
    }else{
        analogWrite(10, couleur2[0]);
        analogWrite(9, couleur2[1]);
        analogWrite(11, couleur2[2]);
        interrupteur=!interrupteur;
    }
}
