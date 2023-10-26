#include <Arduino.h>
#include "timerBouton.hpp"

#define REDBUTTON 2
#define GREENBUTTON 3

int compteur = 0;

void timerButton() {
    // reset clock on button change
    TCCR2A, TCCR2B, TCNT2, TIMSK2 = 0;

    // if one of both button is pressed, we activate clock
    if ((digitalRead(REDBUTTON) + digitalRead(GREENBUTTON))%2) { // (a+b)%2 <=> XOR logic gate
        TIMSK2 |= B00000001; // clock is limited to 256, so it'll loop 2440 times to make 5 sec
    }
    else{
        compteur = 0;
        TIMSK2 &= ~(1 << OCIE2A);
    }

    /*// if one of both button is pressed, we activate clock
    if (digitalRead(REDBUTTON)) {
        boutonAppuye = 0;
        TIMSK2 |= B00000001; // clock is limited to 256, so it'll loop 2440 times to make 5 sec
    }
    else if(digitalRead(GREENBUTTON)){
        //Serial.println(F("Entrée"));
        boutonAppuye = 1;
        TIMSK2 |= B00000001; // clock is limited to 256, so it'll loop 2440 times to make 5 sec
    }
    if(digitalRead(REDBUTTON) == LOW && boutonAppuye == 0){
        compteur = 0;
        TIMSK2 &= ~(1 << OCIE2A); // turn off the timer interrupt
    }
    else if(digitalRead(GREENBUTTON) == LOW && boutonAppuye == 1){
        //Serial.println(F("Sortie"));
        compteur = 0;
        TIMSK2 &= ~(1 << OCIE2A); // turn off the timer interrupt
    }*/
}

ISR(TIMER2_OVF_vect) {
    //Serial.println(compteur); Décommenter pour tester les interrupts
    if (compteur++ < 2440 ) {return;} // 2440 = 5s  
    compteur = 0;
    changeMode();
}
