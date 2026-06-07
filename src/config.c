#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/config.h"

int load_config(const char *filepath, struct config *out) {
    FILE *pconfig_file;
    char temp_str[64];
    char *api_pos;
    pconfig_file = fopen(filepath, "r");

    if (pconfig_file == NULL){
        perror("Error opening file");
        return (-1);
    }

    if (fgets(temp_str, 64, pconfig_file) == NULL){
        perror("File is empty");
        fclose(pconfig_file);
        return (-1);
    }

    api_pos = strstr(temp_str, "=");

    if (api_pos != NULL){
        api_pos++;

        if (*api_pos != '\0' && *api_pos != '\n') {
        
            size_t len = strcspn(api_pos, "\n"); 
            
            if (len < sizeof(out->api_key)) {
                strncpy(out->api_key, api_pos, len);
                out->api_key[len] = '\0';
            }
        }
    }

    fclose(pconfig_file);
    pconfig_file = NULL;

    return 0;
}
