# StationMeteo
Projet bloc système embarqué A2 2023

## timerButton()  

### Description  

Appelle la fonction `changeMode()` lorsqu'un seul bouton est pressé pendant 5 secondes.  
Si les 2 boutons sont préssés ou que l'un d'eux est relaché avant 5 secondes, rien ne se passera.  

### Syntaxe  

`timerBouton()`  

### Parmamètre  

Aucune paramètre.  

### Renvoi  

Aucun renvoi.  

### Exemple de programme  

Le programme suivant allume une LED en fonction du bouton pressé. En rouge si c'est le bouton rouge. En vert si c'est le bouton vert.  
```C++
#include "interrupt.hpp"

#define REDBUTTON 2
#define GREENBUTTON 3

void changeMode() {
    if (digitalRead(REDBUTTON)){
        digitalWrite(9, digitalRead(REDBUTTON));
    }
    if (digitalRead(GREENBUTTON)){
        digitalWrite(10, digitalRead(GREENBUTTON));
    }
}

void setup() {
    Serial.begin(9600);
    attachInterrupt(digitalPinToInterrupt(REDBUTTON), timerButton, CHANGE);
    attachInterrupt(digitalPinToInterrupt(GREENBUTTON), timerButton, CHANGE);
}

void loop() {
  if (digitalRead(REDBUTTON) && digitalRead(GREENBUTTON)) {
    Serial.println("2 boutons activés");
    Serial.println((digitalRead(REDBUTTON) + digitalRead(GREENBUTTON))%2);
  }
}
```
