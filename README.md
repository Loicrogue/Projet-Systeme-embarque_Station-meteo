# StationMeteo
Projet bloc système embarqué A2 2023

## Structure Capteur et Variables

### Description  

Ce programme entête permet de synchroniser toutes les variables entre les différents programmes.  

### Liste des variables  

Nouveau type `capteur` contitué de :  
-   `void* tabDonnee[7]`: un tableau qui stocke les données des capteurs
-   `float moyenneInstantanee`: la moyenne calculé à partir de `tabDonnee`  
-   `int nombrebErreurs`: le nombre de fausse mesure du capteur  
-   `bool defectueux`: désactive le capteur si celui-ci ne marche pas  
-   `bool actif`: met le capteur en fonctionnement selon la configuration  
-   `byte port`: le numéro du port sur lequel le capteur est connecté  

Un tableau qui stock l'ensemble des capteurs `capteur* tabCapteur[10]`  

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