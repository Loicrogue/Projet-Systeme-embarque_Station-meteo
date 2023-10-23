# StationMeteo
Projet bloc système embarqué A2 2023

# ChangerConfig()

## Description

Change la valeur d'une variable globale définie

## Syntax

ChangerConfig("variable name", value)

## Paramètres
variable name : nom de la variable que vous voulez modifiez | Type (STRING)  
value : valeur à attribuer a la variable | Type (int)    

variable name = RESET : rétablie les valeurs par défault de chaque variable

## Return

nom de la variable ou "ERREUR" de type STRING

## Example Code

le code suivant affiche la valeur contenue premierement dans la variable LOG_INTERVALL, il appelle ensuite la fonction ChangerConfig() et il réafiche la valeur de la variable.
grace au parametre reset le programme rétablie la valeur par défault de temp_air a 1
``` 
void setup(){
    Serial.begin(9600);
    Serial.println(TEMP_AIR);
    ChangerConfig("TEMP_AIR",5);
    Serial.println(TEMP_AIR);
    Serial.println(ChangerConfig("RESET",0));
  	Serial.println(TEMP_AIR);
}

void loop(){
    
} 
```

## Warning

la valeur ne doit pas depassé le domaine de définition de la variable choisie sinon la fonction renverra la out of range
