#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/weather.h"

void print_weather(const struct weather_data *pweatherdata) {
    printf("City is: %s\nTemp is: %f\nFeels like: %f\nPrecipitation is %f\nHumidity is %f\nAir quality index is %i", pweatherdata->city_name, pweatherdata->temperature, pweatherdata->feels_like, pweatherdata->precipitation, pweatherdata->humidity, pweatherdata->air_quality_index);
}

