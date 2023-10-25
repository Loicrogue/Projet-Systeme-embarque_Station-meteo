#include <Arduino.h>
#include "timerBouton.hpp"
#include "changeMode.hpp"

#define REDBUTTON 2
#define GREENBUTTON 3

void timerButton() {
    // reset clock on button change
    TCCR2A, TCCR2B, TCNT2, TIMSK2 = 0;

    // if one of both button is pressed, we activate clock
    if ((digitalRead(REDBUTTON) + digitalRead(GREENBUTTON))%2) { // (a+b)%2 <=> XOR logic gate
        TIMSK2 |= B00000001; // clock is limited to 256, so it'll loop 2440 times to make 5 sec
    }
}

ISR(TIMER2_OVF_vect) {
    static int compteur = 0;
    if (compteur++ < 2440 ) {return;}
    compteur = 0;
    changeMode();
}
