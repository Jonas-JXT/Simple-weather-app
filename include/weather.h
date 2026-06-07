#ifndef WEATHER_H
#define WEATHER_H

struct weather_data {
    char city_name[64];
    float temperature;
    float feels_like;
    // float uv_index;
    float precipitation;
    float humidity;
    int air_quality_index;
    float lat;
    float lon;
};

void print_weather(const struct weather_data *data);

#endif