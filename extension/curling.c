#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <curl/curl.h>

#define DATA_ENDPOINT "http://localhost:5000/data"

int get_temperature() {
    return rand() % 100;
}

int get_latitude() {
    return rand() % 100000;
}

int get_longitude() {
    return rand() % 100000;
}

int main(void) {
    CURL *curl;
    CURLcode res;
    int temperature;
    char post_fields[100];
    srand((unsigned) time(0));

    curl = curl_easy_init();

    if (!curl) {
        fprintf(stderr, "Failed to initialise curl!!!\n");
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, DATA_ENDPOINT);

    while (1) {
        snprintf(
            post_fields, 100,
            "temperature=%d&latitude=%d&longitude=%d",
            get_temperature(), get_latitude(), get_longitude()
        );

        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        usleep(500000); // 0.1 seconds probably
    }

    return 0;
}