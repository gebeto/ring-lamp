// ---- Network names. The data pin comes from the board profile: set RING_DATA_PIN in platformio.ini ----
#pragma once
#include "ring/board.h"

const int DATA_PIN = RING_DATA_PIN;        // ring: GPIO 4, to the level shifter, then the panel's DIN (green wire)
const char* const SETUP_WIFI = "RingLamp"; // the lamp's own network, until it knows yours
const char* const SETUP_PASS = "ringlamp";
const char* const HOST = "ringlamp";       // http://ringlamp.local
