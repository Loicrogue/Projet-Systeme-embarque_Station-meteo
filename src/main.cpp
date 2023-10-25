#include <Arduino.h>
#include "changeMode.hpp"
#include "timerBouton.hpp"
#include "lireSerie.hpp"

#define  BOUTON_ROUGE  2
#define  BOUTON_VERT  3
#define  LED_VERT  9
#define  LED_ROUGE  10
#define  LED_BLEU  11

/*
    Problèmes :
- Quand le mode config revient en mode normal, on ne peut plus changer de mode.
- Le timerBouton n'est pas reset quand le bouton est relaché avant la fin des 5 secondes

*/

void setup(){
    pinMode(BOUTON_ROUGE, INPUT); // Initialise les différentes broches
	pinMode(BOUTON_VERT, INPUT);

    pinMode(LED_VERT, OUTPUT);
	pinMode(LED_ROUGE, OUTPUT);
	pinMode(LED_BLEU, OUTPUT);

    Serial.begin(9600);

    changeMode();
    Serial.println(modeActif);
    delay(500);
    attachInterrupt(digitalPinToInterrupt(BOUTON_ROUGE), timerButton, CHANGE);
    attachInterrupt(digitalPinToInterrupt(BOUTON_VERT), timerButton, CHANGE);
}

void loop(){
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
		lireSerie();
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
}