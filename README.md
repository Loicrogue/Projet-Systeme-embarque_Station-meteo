
  

# StationMeteo

Projet bloc système embarqué A2 2023

## formater

### Description
Cette fonction va mettre un tableau remplit de valeurs de type différentes en un nouveau tableau, celui-ci avec mêmes valeurs mais en chaine ce carractère (String).  

### Syntaxe
```c
formater(date_capteur, coordonnes, valeurs, tab_ecrire);
```
### Paramètres
- *date_capteur : Tableau de taille 6, il est composé de la date actuelle sous le format suivant :
```c
date_capteur = {Year, Month, Day, Hour, minute, Second};
```
- *coordonnes: tableau de 2 flottants correspond aux deux coordonnes mesurés (x,y).
- *valeurs : Valeur de type "String".
- *tab_ecrire : Tableau vide qui va être remplit lors l'exécution de la fonction.
### Retours 
Cette fonction ne revoi rien mais modifie le tableau "tab_ecrire" de manière a ce que les informations soient écrivables dans la carte SD.

### Code d'exemple 
```c 
// initialisation de la variable globale que nous souhaitons formater
int valeur = 1.1;   

void setup() {
  Serial.begin(9600);
}

void loop() {
    //Initialisation de nos tableau de valeurs
    int date_capteur[6]={2011,11,11,11,11,11};
    float coordonnees[2]={10.12,10.23};
    //Initialisation d'un tableau vide 
    String tab_ecrire[9];
    //Pppel de la fonction
    formater(*date_capteur,*coordonnees,*valeur,*tab_ecrire);
    //Nous affichons le résultat
    Serial.println(tab_ecrire);
    // Nous retardons de 100 millisecondes entre chaque passage de boucle:
    delay(100);
}

```


## enregistrer
### Description
Cette fonction permet d'enregistrer les données que nous lui fournissons en parramètres. Pour cela, elle vérifie que la carte SD a bien été reconnue, ensuite elle créé les dossier correspondant aux différentes données (température, Préssion, Humidité, luminosité) uniquement si il n'éxistent pas déja. Enfin, les fichiers vont être remplis. Pour cela, la fonction enregistrer se sert de la fonction formater().

### Syntaxe 
```c
enregistrer(capteur *tabCapteur);
```
### Paramètres
- capteur *tabCapteur : Correspond au tableau des valeurs mesurées par les capteurs.
### Retours 
Cette fonction ne revoie rien car elle enregistre simplement les données mesurées par les capteurs dans la carte SD.

### Code d'exemple 

```c
// création de la structure capteur
typedef struct capteur
{
    void* tabDonnee[7];
    float moyenneInstantanee;
    int nombrebErreurs;
    bool defectueux;
    bool actif;
    byte port;
}capteur;

extern capteur tabCapteur[10];
//Appel de la fonction enregistrer 
enregistrer(capteur *tabCapteur);
```

## afficher

### Description

Pendant l'execution du mode maintenance la fonction affiche une interface comportant les differentes données des capteurs, comme l'horloge rtc le gps et les differents capteurs d'environement.
Elle renvoie aussi l'état des capteurs si il sont deffectueux.

### Syntaxe

afficher(tabCapteur)

### Paramètres

capteur *tab_Capteur: Correspond au tableau des capteurs.

### Retours
rien étant donné que la fonction est un void.
En revanche elle renvoie un affichage dans le moniteur serie.

### Example de code
ce programme appele la fonction et renvoie les données et l'état des capteurs

``` 
void setup(){
    Serial.begin(9600);
    afficher(tabCapteur)
}

void loop(){
    
} 
```

## etatCapteur

### Description
Permet de vérifier que les capteurs communiquent bien avec l'Arduino. Pour cela, nous nous servons de l'instruction Wire qui va permettre de tester la connexion.

Ensuite, dans la boucle POUR, le programme teste 2 fois la connexion pour chaque capteurs.

L'instruction Wire.endTransmission permet de mettre fin à la connexion. Si la connexion a échoué, cette instruction retourne False, sinon True.

L'autre instruction Wire.getWireTimeoutFlag() vérifie si un délai d’attente s’est produit et permet aussi de détecter une permet de connexion.

Si le nombre de test de connexion perdues est égal à 2, alors le capteur est considéré comme défectueux.

### Syntaxe 

```etatCapteur(capteur *tab_capteur)```

### Paramètres

La fonction etatCapteur() a pour paramètre la structure tab_capteur qui contient l'ensemble des données et variables de chaque capteurs. 

### Renvois 

La fonction etatCapteur(capteur *tab_capteur) ne retourne rien (type ```void```) . 

## lecture

### Description  

Cette fonction permet de récupérer les informations de l'ensemble des capteurs actifs et fonctionnel.  
Attention, les moyennes instantanées du GPS et de l'heure sont à 0 en permanence.

### Syntaxe  

`lecture()`  

### Parmètre  

Aucun paramètre

### Renvoie  

Aucun renvoie

### Programme exemple

Ce programme effectue une seule lecture de l'ensemble des capteurs

```C++
#include <Arduino.h>
#include <RTClib.h>

#include "acquisition.hpp"

void setup() {
    Serial.begin(9600);
    Serial.println("Acquisition des données");    

    for (int i = 0; i < 10; i++) {
        tabCapteur[i] = (capteur*)calloc(1, sizeof(capteur));
    }
    tabCapteur[0]->actif = 1;
    tabCapteur[1]->actif = 1;
    tabCapteur[2]->actif = 0;
    tabCapteur[3]->actif = 1;
    tabCapteur[4]->actif = 1;
    tabCapteur[5]->actif = 1;

    tabCapteur[5]->port = A1;
    tabCapteur[3]->port = 5;
    tabCapteur[0]->port = 0x76;

    lecture();

    float data;

    for (int i = 0; i < 6; i++) {
        if (i == 1 || i == 2) {continue;}
        data = *(float*)tabCapteur[i]->tabDonnee[0];
        Serial.println(data);
    }
    DateTime date = *(DateTime*)tabCapteur[1]->tabDonnee[0];
    Serial.print(date.day());Serial.print("/");
    Serial.print(date.month());Serial.print("/");
    Serial.print(date.year());Serial.print("|");
    
    Serial.print(date.hour());Serial.print("/");
    Serial.print(date.minute());Serial.print("/");
    Serial.println(date.second());

    float* coords = (float*)tabCapteur[1]->tabDonnee[0];

    Serial.println(coords[0]);
    Serial.println(coords[1]);
}

void loop() {

}
```
Ce programme entête permet de synchroniser toutes les variables entre les différents programmes.  

### Liste des variables  

Nouveau type `capteur` contitué de :  
-   `void* tabDonnee[7]`: un tableau qui stocke les données des capteurs
-   `float moyenneInstantanee`: la moyenne calculé à partir de `tabDonnee`  
-   `int nombrebErreurs`: le nombre de fausse mesure du capteur  
-   `bool defectueux`: désactive le capteur si celui-ci ne marche pas  
-   `bool actif`: met le capteur en fonctionnement selon la configuration  
-   `byte port`: le numéro du port sur lequel le capteur est connecté  

Un tableau qui stock l'ensemble des capteurs `capteur* tabCapteur[10]` dans l'ordre suivant :  
I2C  
-   `0`: BMP280 (Pression et Température): Stocke la pression en `float`  
-   `1`: Horloge RTC: stocke le temps en `Datetime` (RTClib)  
Série  
-   `2`: GPS: Stocke les coordonnées en `float[2]` avec la latitude\[0] et la longitude\[1]  
-   `3`: DHT11 (Humidité et Température): Stocke l'humidité en `float`  
Analogue  
-   `4`: Photo-Résistance: Stocke la luminosité (lux) en `float`  
Sortie Auxiliaire
-   `5`: Température: Stocke la moyenne de température de BMP280 et DHT11 en `float`
Autre Capteurs sans connection définie  
-   Particule fine
-   Courant marin
-   Température de l'eau
-   Pression de l'eau

Un ensemble de variables de configuration en `int` :  
-   `LOG_INTERVALL=10`: le temps entre 2 mesures, en minutes  
-   `TIMEOUT=30`: le temps avant désactivation d'un capteur, en secondes  
-   `TEMP_AIR=1`: Activation du capteur de température, true/false  
-   `MIN_TEMP_AIR=-10`: Valeur minimum en dessous de laquelle le capteur est dit "en erreur", en °C  
-   `MAX_TEMP_AIR=60`: Valeur maximum au dessus de laquelle le capteur est dit "en erreur", en °C  
-   `HYGR=1`: Activation du capteur d'humidité, true/false  
-   `HYGR_MINT=0`: Valeur minimum en dessous de laquelle le capteur est dit "en erreur", en °C  
-   `HYGR_MAXT=50`: Valeur maximum au dessus de laquelle le capteur est dit "en erreur", en °C  
-   `PRESSURE=1`: Activation du capteur de pression, true/false  
-   `PRESSURE_MIN=850`: Valeur minimum en dessous de laquelle le capteur est dit "en erreur", en °C  
-   `PRESSURE_MAX=1080`: Valeur maximum au dessus de laquelle le capteur est dit "en erreur", en °C  
-   `FILE_MAX_SIZE=4096`: taille maximale des fichier .LOG  

Une variable `modeActif` qui enregistrer l'état de fonctionnement actuel :
-   `0`: Mode standard
-   `1`: Mode configuration
-   `2`: Mode économique
-   `3`: Mode maintenance

### Utilisation  

Il suffit de les appeler directement.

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
