
  

# StationMeteo

  

Projet bloc système embarqué A2 2023

  

## timerLed()

  

### Description

Permet de faire clignoter la LED RGB pour signaler une erreur.

### Syntaxe

```timerLed(codeErreur)```

### Paramètres

```codeErreur```: le code d'erreur que l'on veut afficher avec la LED RGB
|Code d'erreur| Couleurs | Signification |
|--|--|--|
| 1 | Rouge et Bleu | Erreur d’accès à l’horloge RTC |
| 2 | Rouge et Jaune | Erreur d’accès aux données du GPS |
| 3 | Rouge et Vert | Erreur accès aux données d’un capteur |
| 4 | Rouge et Vert (Vert plus long) | Données reçues d’un capteur incohérentes - vérification matérielle requise |
| 5 | Rouge et Blanc | Carte SD pleine |
| 6 | Rouge et Blanc (Blanc plus long) | Erreur d’accès ou d’écriture sur la carte SD |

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