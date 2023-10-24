#include <Arduino.h>
#include <ChangerConfig.hpp>

void LireSerie() {
extern String value1; 
extern int intValue2;  
  if(Serial.available()==0){return;}
  Serial.println(F("Entrez une variable avec le format 'VARIABLE=val(int)': "));
  
  String inputString = Serial.readStringUntil('\n'); 

  char delimiter = '=';
  char *inputStr = (char *)inputString.c_str();

  char *token = strtok(inputStr, &delimiter);
  if(inputString == "RESET"){
    ChangerConfig("RESET",0);
  }
  if (token != NULL) {
    value1 = String(token);
    token = strtok(NULL, &delimiter);

    if (token != NULL) {
      intValue2 = (int)token;
      if ((String)intValue2 != (String)token){
        Serial.println("ERREUR");
        return;
      } 
    }
  }
  ChangerConfig(value1,intValue2);
    return;
    
}

