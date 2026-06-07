#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/ui.h"

static const char *RESET = "\033[0m";
static const char *BLUE = "\033[34m";
static const char *RED = "\033[31m";
static const char *GREEN = "\033[32m";
static const char *YELLOW = "\033[33m";
static const char *HIGHRED = "\033[91m";


// static char *color_code[] = {"\e[0;34m", "\e[0;31m", "\e[0m", "\e[0;32m", "\e[0;33m"};

const char* temp_color(float t) {
    if (t <= 20) return BLUE;
    if (t <= 27) return GREEN;
    return RED;
}

const char* humidity_color(float h) {
    if (h < 30) return GREEN;
    if (h <= 60) return YELLOW;
    return RED;
}

// const char* uv_color(float uv) {
//     if (uv <= 2) return BLUE;
//     if (uv <= 5) return GREEN;
//     if (uv <= 7) return YELLOW;
//     if (uv <= 10) return RED;
//     return HIGHRED;
// }

const char* precip_color(float p) {
    if (p <= 2.5) return GREEN;
    if (p <= 10) return YELLOW;
    return RED;
}

const char* air_color(int aqi) {
    if (aqi == 1) return GREEN;
    if (aqi == 2) return BLUE;
    if (aqi == 3) return YELLOW;
    if (aqi == 4) return RED;
    if (aqi == 5) return HIGHRED;
    return RED;
}

const char* aqi_label(int aqi) {
    if (aqi == 1) return "Good";
    if (aqi == 2) return "Fair";
    if (aqi == 3) return "Moderate";
    if (aqi == 4) return "Poor";
    if (aqi == 5) return "Very Poor";
    return "Unknown";
}

void render_weather_card(const struct weather_data *pweatherdata) {
    printf("╔══════════════════════════════╗\n");
    printf("║   %-27s║\n", pweatherdata->city_name);
    printf("╠══════════════════════════════╣\n");
    printf("║  Temp       : %s%-4.1f°C%s%-9s║\n", temp_color(pweatherdata->temperature), pweatherdata->temperature, RESET, "");
    printf("║  Feels like : %s%-4.1f°C%s%-9s║\n", temp_color(pweatherdata->feels_like), pweatherdata->feels_like, RESET, "");
    printf("║  Humidity   : %s%-4.1f%%%s%-10s║\n", humidity_color(pweatherdata->humidity), pweatherdata->humidity, RESET, "");
    // printf("║  UV Index   : %s%-15.0f%s║\n", uv_color(pweatherdata->uv_index), pweatherdata->uv_index, RESET);
    printf("║  Precip.    : %s%-3.1fmm%s%-10s║\n", precip_color(pweatherdata->precipitation), pweatherdata->precipitation, RESET, "");
    printf("║  Air Quality: %s%s%s%-11s║\n", air_color(pweatherdata->air_quality_index), aqi_label(pweatherdata->air_quality_index), RESET, "");
    printf("╚══════════════════════════════╝\n");
}
