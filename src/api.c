#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "../include/api.h"
#include "../lib/cJSON.h"
#include "../include/weather.h"



size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t real_size = size * nmemb;
    struct response_buffer *buf = (struct response_buffer *)userp;
    char *ptr = realloc(buf->data, buf->size + real_size + 1);

    if (ptr == NULL){
        perror("Failed to reallocate memory");
        return 0;
    }

    buf->data = ptr;
    memcpy(buf->data + buf->size, contents, real_size);
    buf->size += real_size;
    buf->data[buf->size] = '\0';

    return real_size;
}

int fetch_weather(const char *city, const char *api_key, struct response_buffer *out){
    out->data = NULL;
    out->size = 0;
    char url[512];
    char *escaped;
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();

    if(curl) {
        escaped = curl_easy_escape(curl, city, 0);
        snprintf(url, sizeof(url), "https://api.openweathermap.org/data/2.5/weather?q=%s&appid=%s&units=metric", escaped, api_key);
        curl_free(escaped);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, out);

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1;
        }
        curl_easy_cleanup(curl);
    }

    return 0;
}

int fetch_aiq(struct weather_data *data, const char *api_key, struct response_buffer *out){
    out->data = NULL;
    out->size = 0;
    char url[512];
    CURL *curl;
    CURLcode res;
    
    snprintf(url, sizeof(url), "https://api.openweathermap.org/data/2.5/air_pollution?lat=%f&lon=%f&appid=%s", data->lat, data->lon, api_key);

    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, out);

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            curl_easy_cleanup(curl);
            return -1;
        }
        curl_easy_cleanup(curl);
    }

    cJSON *monitor_json = cJSON_Parse(out->data);

    if (monitor_json == NULL)
    {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL)
        {
            fprintf(stderr, "Error before: %s\n", error_ptr);
        }
        return -1;
    }

    const cJSON *aqi = NULL;
    aqi = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(cJSON_GetArrayItem(cJSON_GetObjectItemCaseSensitive(monitor_json, "list"), 0), "main"), "aqi");

    data->air_quality_index = aqi->valuedouble;
    cJSON_Delete(monitor_json);


    return 0;
}

int parse_weather(const char *json, struct weather_data *out){
    cJSON *monitor_json = cJSON_Parse(json);
    const cJSON *city_name = NULL;
    const cJSON *temperature = NULL;
    const cJSON *feels_like = NULL;
    const cJSON *humidity = NULL;
    const cJSON *precipitation = NULL;
    const cJSON *lat = NULL;
    const cJSON *lon = NULL;
    cJSON *cod = cJSON_GetObjectItemCaseSensitive(monitor_json, "cod");

    if (monitor_json == NULL)
    {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL)
        {
            fprintf(stderr, "Error before: %s\n", error_ptr);
        }
        return -1;
    }

    if (cJSON_IsString(cod) && strcmp(cod->valuestring, "404") == 0) {
        cJSON_Delete(monitor_json);
        return -1;
    }

    precipitation = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "rain"), "1h");
    if (cJSON_IsNumber(precipitation))
    {
        out->precipitation = precipitation->valuedouble;
    } else {
        out->precipitation = 0.0;
    }

    city_name = cJSON_GetObjectItemCaseSensitive(monitor_json, "name");
    temperature = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "main"), "temp");
    feels_like = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "main"), "feels_like");
    humidity = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "main"), "humidity");
    lat = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "coord"), "lat");
    lon = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(monitor_json, "coord"), "lon");

    strncpy(out->city_name, city_name->valuestring, sizeof(out->city_name) - 1);
    out->temperature = temperature->valuedouble;
    out->feels_like = feels_like->valuedouble;
    out->humidity = humidity->valuedouble;
    out->lat = lat->valuedouble;
    out->lon = lon->valuedouble;
    cJSON_Delete(monitor_json);

    return 0;
}