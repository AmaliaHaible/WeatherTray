typedef struct {
    float temp;
    int precipitation_probability;
    int weather_code;
    char *isotime;
} weatherdatapoint;

typedef struct {
    weatherdatapoint current;
    weatherdatapoint in1hour;
    weatherdatapoint in2hour;
    weatherdatapoint in3hour;
} weatherdata;

int get_weather_data(weatherdata * output, float lat, float lon);
void print_data(weatherdata *output);
