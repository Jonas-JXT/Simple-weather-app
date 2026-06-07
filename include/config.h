#ifndef CONFIG_H
#define CONFIG_H

struct config {
    char api_key[64];
};

int load_config(const char *filepath, struct config *out);

#endif