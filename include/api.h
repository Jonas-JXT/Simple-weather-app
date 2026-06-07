#ifndef API_H
#define API_H
#include <stdio.h>
#include "weather.h"

struct response_buffer {
    char *data;
    size_t size;
};

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp);

int fetch_weather(const char *city, const char *api_key, struct response_buffer *out);

int fetch_aiq(struct weather_data *data, const char *api_key, struct response_buffer *out);

int parse_weather(const char *json, struct weather_data *out);

#endif