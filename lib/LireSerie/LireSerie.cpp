#include <Arduino.h>
#include "changerConfig.hpp"
#include "lireSerie.hpp"
#include "changeMode.hpp"



bool isNumber(const String &str) {
  int strLength = str.length();
  for (int i = 0; i < strLength; i++) {
    char c = str.charAt(i);
    if ((i == 0 && c == '-') || isdigit(c)) {
      continue;
    } else {
      return false;
    }
  }
  return true;
}
void lireSerie() {
  String value1;
  int intValue2;
  
  static long time = 0;

  if (Serial.available() == 0) {
    if(millis() >= time + (long)1800000){ // 1 800 000 = 30 minutes

      modeActif = 0;
      initDone = 1;
      Serial.println("Timeout config" + (String)modeActif);
    }
    return;
  }
  time = millis();
    
  String inputString = Serial.readStringUntil('\n');
  Serial.println(inputString);


  
  char delimiter = '=';

  
  if (inputString == F("RESET")) {
    changerConfig("RESET", 0);
    Serial.println(F("Les valeurs sont remises par defaut"));
    Serial.println(F("---------"));
    return;
  }

  if (inputString.indexOf(delimiter) == -1) {
    Serial.println(F("Erreur : Le delimiteur est incorrect, veuillez utilisez '=' "));
    Serial.println(F("---------"));
    return;
  }
  
char *inputStr = (char *)inputString.c_str();

  char *token = strtok(inputStr, &delimiter);
  
  if (token != NULL) {
    value1 = String(token);
    token = strtok(NULL, &delimiter);

    if (token != NULL) {
      
      if (!isNumber(token)) {
        Serial.println(F("Erreur: La valeur precise n'est pas un nombre."));
        Serial.println(F("---------"));
        return;}

     	intValue2 = atoi(token);
      
    	}
    else{
    Serial.println(F("Erreur: Veuillez ecrire une commande sous la forme de VARIABLE=val(int)"));
    Serial.println(F("---------"));
    return;
    }
    
  }

  String func = changerConfig(value1, intValue2);
  if (func == F("ERROR")) {
    Serial.println(F("Erreur: variable inconnue"));
    Serial.println(F("---------"));
    return;
  }
  if (func == F("OUT OF RANGE")) {
    Serial.println(F("Erreur: Out of range"));
    Serial.println(F("---------"));
    return;
  }
  Serial.println("Changement applique sur " + value1);
  Serial.println(F("---------"));
  return;
}
