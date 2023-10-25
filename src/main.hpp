#include <Arduino.h>
#include <Wire.h>
#include <etatapteur.hpp>
#include <Variables.hpp>

void setup()
{
    Wire.begin();
    Wire.setWireTimeout(2000);
    //---------
    Serial.begin(9600);
    for (int i = 0; i < 10; i++)
    {
        Tab_capteur[i] = (capteur *)calloc(1, sizeof(capteur));
    }
}

void loop()
{
    // code principal
}