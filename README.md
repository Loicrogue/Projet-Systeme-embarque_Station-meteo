
## <center> Bibliothèques
Nous allons commencer par importer les bibiothèques qui vont nous servir pour réaliser nos fonction. 
Notament les suivantes :
- "Arduino.h" : Celle ci est essentielle pour la programation sur arduino, elle nous fournit les fonctions et les définitions de base pour la programation en Arduino  
- "SdFat.h" : Permet d'étendre les capacités de stockage de la carte SD sur les plates-formes Arduino.
- "RTClib.h" : (Real Time Clock) Compte le temps qui passe de façon autonome. Elle nous permettra de dater les mesures.


## <center>Fonction formater

### Description
Cette fonction va mettre un tableau remplit de valeurs de type différentes en un nouveau tableau, celui-ci avec mêmes valeurs mais en chaine ce carractère (String).  

### Synthaxe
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
### Returns 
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


# <center>Fonction enregistrer
### Description
Cette fonction permet d'enregistrer les données que nous lui fournissons en parramètres. Pour cela, elle vérifie que la carte SD a bien été reconnue, ensuite elle créé les dossier correspondant aux différentes données (température, Préssion, Humidité, luminosité) uniquement si il n'éxistent pas déja. Enfin, les fichiers vont être remplis. Pour cela, la fonction enregistrer se sert de la fonction formater().

### Synthaxe 
```c
enregistrer(capteur *tabCapteur);
```
### Paramètres
- capteur *tabCapteur : Correspond au tableau des valeurs mesurées par les capteurs.
### Returns 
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