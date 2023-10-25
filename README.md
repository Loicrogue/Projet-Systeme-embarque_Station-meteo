# StationMeteo
Projet bloc système embarqué A2 2023

# LireSerie()

## Description

lit l'entré de l'utilisateur afin de separer la variable de la valeur.

## Syntax

### fonction:  
LireSerie()  

### Moniteur Série  
VARIABLE=val(int)


## Paramètres

VARIABLE : nom de la variable que vous voulez modifiez | Type (STRING)  
val : valeur à attribuer a la variable | Type (int)    

reset : pour la fonction RESET il n'y a pas besoin de preciser la valeur  

## Return

nom de la variable ou "ERREUR" de type STRING

## Example Code

Ici un simple appel de la fonction suffit, il faudra en revanche ecrire une commande dans le moniteur série pour déclenché le programme.Lorsque l'on tape une commande du type VARIABLE=val(int) le programme nous affiche "changemenent appliqué sur VARIABLE"
``` 
void setup() {
  Serial.begin(9600);

}

void loop() {
  
  LireSerie();
}
```

## Warning

la syntax doit correctement être respecter.
Sinon le programme affichera une erreur en fonction de notre erreru de syntax.
