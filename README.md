
# StationMeteo

  

Projet bloc système embarqué A2 2023

  

## timerLed()

  

### Description

Permet de faire clignoter la LED RGB pour signaler une erreur.

### Syntaxe

```timerLed(codeErreur)```

### Paramètres

```codeErreur```: le code d'erreur que l'on veut afficher avec la LED RGB


### Renvois

Ne renvoi rien.

### Exemple de code

Ce code permet d'afficher le code d'erreur 1 (clignotement rouge et bleu).

```c
#include  <Arduino.h>
#include  "timerLed.hpp"

void  setup(){
timerLed(1);
}

void  loop(){

}
```
