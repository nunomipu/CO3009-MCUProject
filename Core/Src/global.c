#include "global.h"

SystemState_t status = INIT_SYSTEM;

int time_red   = 5;
int time_amber = 2;
int time_green = 3;

int countdown_road1 = 5;
int countdown_road2 = 3;

int temp_time = 5;
uint8_t tune_error = 0;
uint8_t tune_saved = 0;
uint8_t show_dht_screen = 0;
uint8_t dht20_ok = 0;

float env_temperature = 0.0f;
float env_humidity    = 0.0f;
