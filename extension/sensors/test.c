#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <unistd.h>

// https://curl.se/libcurl/c/http-post.html

#define SENSORS_ENDPOINT "http://127.0.0.1:8080/sensors"

int main(void) {
    CURL *curl = curl_easy_init();
    CURLcode res;

    char post_fields[100];
    int longitude, latitude;

    while (1) {
        curl_easy_setopt(curl, CURLOPT_URL, SENSORS_ENDPOINT);

        longitude = rand() % 100;
        latitude = rand() % 100;
        

        snprintf(post_fields, 100, "longitude=%d&latitude=%d", longitude, latitude);

        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);

        res = curl_easy_perform(curl);

        printf("longitude = %d, latitude = %d\n", longitude, latitude);
        sleep(0.1);
    }
}
