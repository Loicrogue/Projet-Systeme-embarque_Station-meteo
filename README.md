
  

# StationMeteo
  
Projet bloc système embarqué A2 2023

## LireSerie()

### Description

Lit l'entré de l'utilisateur afin de separer la variable de la valeur.
Si il y a une activité superieur a 30 min le programme basculera en mode standard.

### Syntaxe

### fonction:  
LireSerie()  

### Moniteur Série  
VARIABLE=val(int)


### Paramètres

VARIABLE : nom de la variable que vous voulez modifiez | Type (STRING)  
val : valeur à attribuer a la variable | Type (int)    

RESET : pour la fonction RESET il n'y a pas besoin de preciser la valeur  

### Retours

Changement appliqué sur "VARIABLE" ou Erreur.

### Example de code

Ici un simple appel de la fonction suffit, il faudra en revanche ecrire une commande dans le moniteur série pour déclenché le programme.Lorsque l'on tape une commande du type VARIABLE=val(int) le programme nous affiche "changemenent appliqué sur VARIABLE"
``` 
void setup() {
  Serial.begin(9600);

}

void loop() {
  
  LireSerie();
}
```

### Warning

La syntax doit correctement être respecter.
Sinon le programme affichera une erreur en fonction de notre erreur de syntax.

## timerButton()  

### Description  

Appelle la fonction `changeMode()` lorsqu'un seul bouton est pressé pendant 5 secondes.  
Si les 2 boutons sont préssés ou que l'un d'eux est relaché avant 5 secondes, rien ne se passera.  

### Syntaxe  

`timerBouton()`  

### Parmamètre  

Aucun paramètre.  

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

## changeMode()

### Description

Permet de passer d'un mode de fonctionnement à l'autre parmi les modes Standard, Economique, Maintenance, et Configuration.

Le mode actif est accessible via l'entier global ```modeActif```.

### Syntaxe

```changeMode()```

### Paramètres

La fonction changeMode() n'a pas de paramètres.

### Renvois

La fonction changeMode() ne retourne rien (type ```void```)

### Exemple de code

```c
/* Fait apparaître les différents modes à l'aide d'une LED RGB*/

#include  <Arduino.h>
#include  "changeMode.hpp"

#define  BOUTON_ROUGE  2
#define  BOUTON_VERT  3
#define  LED_VERT  9
#define  LED_ROUGE  10
#define  LED_BLEU  11

void  setup(){
	pinMode(BOUTON_ROUGE, INPUT); // Initialise les différentes broches
	pinMode(BOUTON_VERT, INPUT);
	
	pinMode(LED_VERT, OUTPUT);
	pinMode(LED_ROUGE, OUTPUT);
	pinMode(LED_VERT, OUTPUT);
	
	Serial.begin(9600); // Initialise le port série

	changeMode();
	Serial.println(modeActif);
	delay(500);
}

void  loop(){
	Serial.println(modeActif);

	if(modeActif  ==  0 ){ // Standard
		analogWrite(LED_ROUGE, 0);
		analogWrite(LED_VERT, 255); // Vert
		analogWrite(LED_BLEU, 0);

		// Tout les capteurs actifs
	}
	else  if(modeActif  ==  1){ // Config
		analogWrite(LED_ROUGE, 255);
		analogWrite(LED_VERT, 50); // Jaune
		analogWrite(LED_BLEU, 0);

		// Tout les capteurs désactivés
		// Permettre la config
		// 30 min d'inactivité = retour au mode Standard
	}
	else  if(modeActif  ==  2){ // Eco
		analogWrite(LED_ROUGE, 0);
		analogWrite(LED_VERT, 0); // Bleu
		analogWrite(LED_BLEU, 255);

		// Désactiver certains capteurs
	}

	else  if(modeActif  ==  3){ // Maintenance
		analogWrite(LED_ROUGE, 255);
		analogWrite(LED_VERT, 25); // Orange
		analogWrite(LED_BLEU, 0);

		// Arrêter l'enregistrement sur la carte SD
		// Montrer les données des capteurs sur le port série
	}
	delay(500);

	changeMode();
}```
