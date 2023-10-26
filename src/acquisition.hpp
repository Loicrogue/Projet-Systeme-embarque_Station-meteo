#ifndef ACQUISITION_H_
#define ACQUISITION_H_

#include <Arduino.h>

#include <SPI.h>
#include <SoftwareSerial.h>

#include <DHT.h>

#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_BMP280.h>

#include "variables.hpp"
//#include "timerLED.hpp"

extern RTC_DS1307 RTC;
extern Adafruit_BMP280 bmp;

extern SoftwareSerial GPS;
extern DHT dht11;

int lecture();

#endif