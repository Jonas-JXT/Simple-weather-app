#ifndef UI_H
#define UI_H
#include "../include/weather.h"

const char* temp_color(float t);
const char* humidity_color(float h);
const char* precip_color(float p);
const char* air_color(int aqi);
const char* aqi_label(int aqi);
void render_weather_card(const struct weather_data *pweatherdata);

#endif