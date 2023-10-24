# StationMeteo

Projet bloc système embarqué A2 2023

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
}
