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

## Return

nom de la variable ou "ERREUR" de type STRING

## Example Code

le code suivant affiche la valeur contenue premierement dans la variable LOG_INTERVALL, il appelle ensuite la fonction ChangerConfig() et il réafiche la valeur de la variable.
``` 
void setup(){
    Serial.begin(9600);
    Serial.println(LOG_INTERVALL);
    ChangerConfig("LOG_INTERVALL",5);
    Serial.println(LOG_INTERVALL);
}

void loop(){
    
} 
```

