#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <curl/curl.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "read_gps.h"

#define DATA_ENDPOINT "http://localhost:5000/data"

void send_data(double latitude, double longitude) {
    CURL *curl;
    CURLcode res;
    char post_fields[100];

    curl = curl_easy_init();

    if (!curl) {
        fprintf(stderr, "Failed to initialise curl!!!\n");
        return;
    }

    sprintf(post_fields, "latitude=%f&longitude=%f", latitude, longitude);

    curl_easy_setopt(curl, CURLOPT_URL, DATA_ENDPOINT);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);

    res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }

    curl_easy_cleanup(curl);
}

int main(void) {
    int fd;
    char buffer[SIZE];
    size_t r;
    int i = 0;

    fd = open(GPS_PATH, O_RDONLY);

    if (fd == -1) {
        fprintf(stderr, "Unable to open file %s\n", GPS_PATH);
        return EXIT_FAILURE;
    }

    while (1) {
        r = read(fd, &buffer[i++], 1);

        if (r == 0) {
            break;
        } else if (r == -1) {
            fprintf(stderr,"File read error\n");
            break;
        }

        if (buffer[i - 1] == '\n') {
            buffer[i - 1] = '\0';
            DoublePair coords = parse_gga(buffer);
            send_data(coords.first, coords.second);
            sleep(1);

            strcpy(buffer, "");
            i = 0;
        }

    }

    close(fd);

    return EXIT_SUCCESS;
}
