#ifndef GLOABLS_H
#define GLOABLS_H

#include <Arduino.h>
#include <SPIFFS.h>

#define UMEKO_FS SPIFFS
uint8_t brightness = 255;
const char* global_ssid; // your network SSID (name)
const char* global_password; // your network password (use for WPA, or use as key for WEP)


#endif


