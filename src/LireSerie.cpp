#include <Arduino.h>

void LireSerie() {
extern String value1; 
extern int intValue2;  
  Serial.println("Entrez une variable avec le format 'VARIABLE=val(int)': ");
  
  String inputString = Serial.readStringUntil('\n'); 

  char delimiter = '=';
  char *inputStr = (char *)inputString.c_str();

  char *token = strtok(inputStr, &delimiter);

  if (token != NULL) {
    value1 = String(token);
    token = strtok(NULL, &delimiter);

    if (token != NULL) {
      intValue2 = atoi(token); 
    }
  }
}

