#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/weather.h"
#include "../include/ui.h"
#include "../include/config.h"
#include <windows.h>
#include <curl/curl.h>
#include "../include/api.h"
#include "../lib/cJSON.h"


int main() {
    SetConsoleOutputCP(65001);
    char filename[] = {"config/config.txt"};
    struct config config_file;
    struct response_buffer response;
    char country[64];
    struct weather_data *pweatherdata, weather_data = {0};
    pweatherdata = &weather_data;

    printf("Weather App starting...\n");
    curl_global_init(CURL_GLOBAL_ALL);
    while (true){
        
        printf("Enter city name (or 'quit' to exit): ");

        if (fgets(country, sizeof(country), stdin) == NULL){
            printf("Error reading input.\n");
            break;
        }

        country[strcspn(country, "\n")] = '\0';

        if (strlen(country) == 0){
            printf("No input entered, please try again.\n");
            continue;
        } else if (strcmp(country, "quit") == 0){
            printf("Exiting program...\n");
            break;
        } else{
            while (true){
                load_config(filename, &config_file);

                fetch_weather(country, config_file.api_key, &response);
                
                if (parse_weather(response.data, pweatherdata) == -1) {
                    printf("City not found please try again\n");
                    free(response.data);
                    break;
                } else{
                    free(response.data);
                    fetch_aiq(pweatherdata, config_file.api_key, &response);
                    free(response.data);
                    render_weather_card(pweatherdata);
                    break;
                }
            }
            continue;
        }
    }

    curl_global_cleanup();
    return 0;
}