# StationMeteo
Projet bloc système embarqué A2 2023

# void afficher()

## Description

Pendant l'execution du mode maintenance la fonction affiche une interface comportant les differentes données des capteurs, comme l'horloge rtc le gps et les differents capteurs d'environement.
Elle renvoie aussi l'état des capteurs si il sont deffectueux.

## Syntax

afficher(tabCapteur)

## Paramètres

capteur *tab_Capteur: Correspond au tableau des capteurs.

## Return

rien étant donné que la fonction est un void.
En revanche elle renvoie un affichage dans le moniteur serie.

## Example Code
ce programme appele la fonction et renvoie les données et l'état des capteurs

``` 
void setup(){
    Serial.begin(9600);
    afficher(tabCapteur)
}

void loop(){
    
} 
```
