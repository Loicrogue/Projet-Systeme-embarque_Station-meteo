
# StationMeteo

Projet bloc système embarqué A2 2023

##  timerLed()

### Description
Permet de faire clignoter la LED RGB à 1Hz entre deux couleurs.
### Syntaxe
```timerLed(couleur1, couleur2)```
### Paramètres
```couleur1```: la première couleur de la LED. Est une liste d' ```int``` de la forme [G,R,B] (Vert, Rouge, Bleu).  
```couleur2```: la deuxième couleur de la LED. Est une liste d' ```int``` de la forme [G,R,B] (Vert, Rouge, Bleu).
### Renvois
Ne renvoi rien.
### Exemple de code
Ce code permet de faire clignoter la LED en rouge et en bleu.
```c
#include  <Arduino.h>
#include  "timerLed.hpp"

int  couleur1[3] = {0,255,0};
int  couleur2[3] = {0,0,255};

void  setup(){
	timerLed(couleur1, couleur2);
}

void  loop(){}
```
