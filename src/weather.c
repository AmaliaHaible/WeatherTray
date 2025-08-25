#include "weather.h"
// #include "cJSON.h"
#include "jsonc.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct memory {
    char *response;
    size_t size;
};

size_t write_callback(void *data, size_t size, size_t nmemb, void *userp) {
    size_t total_size = size * nmemb;
    struct memory *mem = (struct memory *)userp;
    mem->response = realloc(mem->response, mem->size + total_size + 1);
    if (mem->response == NULL)
        return 0;
    memcpy(&(mem->response[mem->size]), data, total_size);
    mem->size += total_size;
    mem->response[mem->size] = '\0';
    return total_size;
}

float str_to_float_free(char *input) {
    float res = strtof(input, NULL);
    free(input);
    return res;
}

int str_to_int_free(char *input) {
    int res = atoi(input);
    free(input);
    return res;
}

void print_data(weatherdata *output) { 
    printf("Hour0 T: %.2f R: %d%% W: %d\n", output->current.temp, output->current.precipitation_probability, output->current.weather_code); 
    printf("Hour1 T: %.2f R: %d%% W: %d\n", output->in1hour.temp, output->in1hour.precipitation_probability, output->in1hour.weather_code); 
    printf("Hour2 T: %.2f R: %d%% W: %d\n", output->in2hour.temp, output->in2hour.precipitation_probability, output->in2hour.weather_code); 
    printf("Hour3 T: %.2f R: %d%% W: %d\n", output->in3hour.temp, output->in3hour.precipitation_probability, output->in3hour.weather_code); 
}

int get_weather_data(weatherdata *output, float lat, float lon) {
    CURL *curl = curl_easy_init();
    struct memory chunk = {0};
    if (curl) {
        char buffer[400];
        // TODO: Not hardcode timezone
        sprintf(buffer,
                "https://api.open-meteo.com/v1/"
                "forecast?latitude=%.2f&longitude=%.2f&current=temperature_2m,precipitation_probability,weather_code&hourly=temperature_2m,precipitation_probability,weather_code&timezone=auto"
                "&forecast_hours=4",
                lat, lon);
        // printf("%s\n", buffer);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0);
        curl_easy_setopt(curl, CURLOPT_URL, buffer);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &chunk);
        CURLcode res = curl_easy_perform(curl);
        // printf("Finished Request\n");
        if (res == CURLE_OK) {
            // output->current.temp = str_to_float_free(json_get(chunk.response, "current.temperature_2m"));
            // output->current.precipitation_probability = str_to_int_free(json_get(chunk.response, "current.precipitation_probability"));
            // output->current.weather_code = str_to_int_free(json_get(chunk.response, "current.weather_code"));
            // // printf("Current T: %f R: %d%% W: %d\n", output->current.temp, output->current.precipitation_probability, output->current.weather_code);
            //
            // int current_timestamp = str_to_int_free(json_get(chunk.response, "current.time"));
            // int i;
            // char *timestampstr;
            // for (i = 0; (timestampstr = json_getl(chunk.response, "hourly.time.%d", i)); i++) {
            //     if (str_to_int_free(timestampstr) > current_timestamp)
            //         break;
            // }
            // // printf("Curr timestamp: %d\n", current_timestamp);
            // // printf("Next timestamp: %d, Index: %d\n", str_to_int_free(json_getl(chunk.response, "hourly.time.%d", i)), i);
            //
            // // uhh why is hardcoded? clearly hardcoding this is wrong. why would i ever do this :(
            // output->in1hour.temp = str_to_float_free(json_getl(chunk.response, "hourly.temperature_2m.%d", i));
            // output->in1hour.precipitation_probability = str_to_int_free(json_getl(chunk.response, "hourly.precipitation_probability.%d", i));
            // output->in1hour.weather_code = str_to_int_free(json_getl(chunk.response, "hourly.weather_code.%d", i));
            // output->in2hour.temp = str_to_float_free(json_getl(chunk.response, "hourly.temperature_2m.%d", i + 1));
            // output->in2hour.precipitation_probability = str_to_int_free(json_getl(chunk.response, "hourly. iprecipitation_probability.%d", i + 1));
            // output->in2hour.weather_code = str_to_int_free(json_getl(chunk.response, "hourly.weather_code. i%d", i + 1));
            // output->in3hour.temp = str_to_float_free(json_getl(chunk.response, "hourly.temperature_2m.%d", i + 2));
            // output->in3hour.precipitation_probability = str_to_int_free(json_getl(chunk.response, "hourly. iprecipitation_probability.%d", i + 2));
            // output->in3hour.weather_code = str_to_int_free(json_getl(chunk.response, "hourly.weather_code. i%d", i + 2));
            output->current.temp = str_to_float_free(json_get(chunk.response, "hourly.temperature_2m.0"));
            output->current.precipitation_probability = str_to_int_free(json_get(chunk.response, "hourly.precipitation_probability.0"));
            output->current.weather_code = str_to_int_free(json_get(chunk.response, "hourly.weather_code.0"));
            output->current.isotime = json_get(chunk.response, "hourly.time.0");
            output->in1hour.temp = str_to_float_free(json_get(chunk.response, "hourly.temperature_2m.1"));
            output->in1hour.precipitation_probability = str_to_int_free(json_get(chunk.response, "hourly.precipitation_probability.1"));
            output->in1hour.weather_code = str_to_int_free(json_get(chunk.response, "hourly.weather_code.1"));
            output->in1hour.isotime = json_get(chunk.response, "hourly.time.1");
            output->in2hour.temp = str_to_float_free(json_get(chunk.response, "hourly.temperature_2m.2"));
            output->in2hour.precipitation_probability = str_to_int_free(json_get(chunk.response, "hourly.precipitation_probability.2"));
            output->in2hour.weather_code = str_to_int_free(json_get(chunk.response, "hourly.weather_code.2"));
            output->in2hour.isotime = json_get(chunk.response, "hourly.time.2");
            output->in3hour.temp = str_to_float_free(json_get(chunk.response, "hourly.temperature_2m.3"));
            output->in3hour.precipitation_probability = str_to_int_free(json_get(chunk.response, "hourly.precipitation_probability.3"));
            output->in3hour.weather_code = str_to_int_free(json_get(chunk.response, "hourly.weather_code.3"));
            output->in3hour.isotime = json_get(chunk.response, "hourly.time.3");
        } else {
            printf("FAILED CURL, %d\n", res);
        }
        curl_easy_cleanup(curl);
        free(chunk.response);
    }
    return 0;
}
