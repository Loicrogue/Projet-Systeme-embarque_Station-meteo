#include <Arduino.h>
#include <Wire.h>
#include "changeMode.hpp"
#include "timerBouton.hpp"
#include "lireSerie.hpp"
#include "etatCapteur.hpp"
#include "acquisition.hpp"
#include "changerConfig.hpp"
#include "afficher.hpp"

#define  BOUTON_ROUGE  2
#define  BOUTON_VERT  3
#define  LED_VERT  9
#define  LED_ROUGE  10
#define  LED_BLEU  11

void setup(){
    pinMode(BOUTON_ROUGE, INPUT); // Initialise les différentes broches
	pinMode(BOUTON_VERT, INPUT);

    pinMode(LED_VERT, OUTPUT);
	pinMode(LED_ROUGE, OUTPUT);
	pinMode(LED_BLEU, OUTPUT);

	changerConfig("RESET", 0);

	tabCapteur[0].port = 0x76; // Pression I2C
	tabCapteur[1].port= 0x68; // RTC I2C
	//tabCapteur[2].port= ;
	tabCapteur[3].port= 5; // DHT
	tabCapteur[4].port= A1 ; // Luxmètre

    Serial.begin(9600);
	Wire.begin();
    RTC.begin();
	bmp.begin(tabCapteur[0].port);
	dht11.begin();

    changeMode();
    Serial.println(modeActif);
    delay(500);
    attachInterrupt(digitalPinToInterrupt(BOUTON_ROUGE), timerButton, CHANGE);
    attachInterrupt(digitalPinToInterrupt(BOUTON_VERT), timerButton, CHANGE);

	for(int i = 0; i < 10; i++){
		tabCapteur[i].actif = true;
	}
	//tabCapteur[1].actif = false;
	tabCapteur[2].actif = false;

	
}

void loop(){

	if(boucler){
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
		}
		static unsigned long intervalle = millis();

		if(modeActif != 1 && millis() >= intervalle){
			
			int derniereMesure = (lecture());
			//Serial.print('\n');
			for (int i = 0; i < 10; i++) {
				if (i == 1 || i == 2) {continue;}
				double somme = 0;
				for (int j = 0; j < 7; j++){
				 	somme = somme + *(float*)tabCapteur[i].tabDonnee[j];
					//Serial.println(*(float*)tabCapteur[i].tabDonnee[j]);
				}
				tabCapteur[i].moyenneInstantanee = (float)somme/7;
				//Serial.println(tabCapteur[i].moyenneInstantanee);

				
			}
			//Serial.println("----------");

			if(modeActif == 3){
				afficher(tabCapteur);
				/*Serial.print('\n');
				for (int i = 0; i < 10; i++) {
					if (i == 1 || i == 2) {continue;}
					Serial.println(*(float*)tabCapteur[i].tabDonnee[derniereMesure-1]);
				}*/
			}

			intervalle = millis() + 1000.0 * LOG_INTERVALL;
		}
		static unsigned long deco = millis();

		if(modeActif != 1 && millis() >= deco){
			etatCapteur(tabCapteur);
			deco = millis() + 1000.0 * TIMEOUT;
		}
	}
}