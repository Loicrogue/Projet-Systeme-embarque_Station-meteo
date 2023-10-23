# StationMeteo
Projet bloc système embarqué A2 2023

### ChangerConfig()

## Description

change la valeur d'une variable globale définie

## Syntax

ChangerConfig(fonction name, value)

## Return

nom de la fonction ou erreur

## Example Code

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

