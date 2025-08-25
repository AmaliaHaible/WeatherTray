typedef struct {
    float temp;
    int precipitation_probability;
    int weather_code;
} weatherdatapoint;

typedef struct {
    weatherdatapoint current;
    weatherdatapoint in1hour;
    weatherdatapoint in2hour;
    weatherdatapoint in3hour;
} weatherdata;


int curl_example(weatherdata*, float, float);
void print_data(weatherdata *output);
