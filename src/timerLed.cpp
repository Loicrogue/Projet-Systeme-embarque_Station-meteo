#include <Arduino.h>
#include "timerLed.hpp"

int *ptr_couleurLed1;
int *ptr_couleurLed2;

void timerLed(int *couleur1, int *couleur2){
    pinMode(11, OUTPUT);
    cli();

    TCCR0A = 0;
    TCCR0B = 0;

    TCCR0B |= B00000101;

    TIMSK0 |= B00000010;

    OCR0A = 255;
    sei();

    ptr_couleurLed1 = couleur1;
    ptr_couleurLed2 = couleur2;

}

ISR(TIMER0_COMPA_vect){
    static int compteur = 0;
    static bool interrupteur = false;
    if(compteur++ < 30){return;}
    compteur = 0;
    TCNT0 = 0;

    if(interrupteur){
        analogWrite(9, ptr_couleurLed1[0]);
        analogWrite(10, ptr_couleurLed1[1]);
        analogWrite(11, ptr_couleurLed1[2]);
        interrupteur=!interrupteur;
    }else{
        analogWrite(9, ptr_couleurLed2[0]);
        analogWrite(10, ptr_couleurLed2[1]);
        analogWrite(11, ptr_couleurLed2[2]);
        interrupteur=!interrupteur;
    }
}
