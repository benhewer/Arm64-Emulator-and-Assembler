#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <assert.h>
#include <time.h>
#include <curl/curl.h>
#include "../include/defs.h"
#include "GPIO_Reader.h"

typedef struct {
    double longitude;
    double latitude;
    int air_qual;
    double g_value;
} Status_Data;

volatile u32 *gpio;

Status_Data *status = &((Status_Data) { 
    .longitude = 0.0,
    .latitude = 0.0,
    .air_qual = 0,
    .g_value = 0,
    });

enum fsel_type {
    INPUT,
    OUTPUT,
};

static void log_file(FILE *fptr) {
    time_t t = time(NULL);
    struct tm *local_t = localtime(&t); 
    fprintf(fptr, "%04d-%02d-%02d %02d:%02d:%02d ",
        local_t->tm_year + 1900,
        local_t->tm_mon + 1,
        local_t->tm_mday,
        local_t->tm_hour,
        local_t->tm_min,
        local_t->tm_sec);
    fprintf(fptr, "Long: %f Lat: %f AirQuality: %d GValue: %f\n",
        status->longitude,
        status->latitude,
        status->air_qual,
        status->g_value);

}

static void set_IO(int pin_number, enum fsel_type func ) {
    // pre: pin_number is 0-40 inclusive
    assert(pin_number >= 0 && pin_number <= 40);
    // get the fsel register
    int fsel_reg = gpio[PIN_FSEL_REG(pin_number)];
    // get the position of the fsel in the register
    int fsel_pos = PIN_FSEL_SHIFT(pin_number);
    // clear the original value and set 
    fsel_reg &= FSEL_CLEAR(fsel_pos);
    fsel_reg |= FSEL_SET(func, fsel_pos);
    gpio[PIN_FSEL_REG(pin_number)] = fsel_reg;
}

static int gpio_read_level(int pin_number) {
    assert(pin_number >= 0 && pin_number <= 40);
    // check if the pin number falls in GPLEV1
    int is_gplev1 = pin_number >= 32 ? 1 : 0;
    // select the bit corresponding to pin_number
    return ((gpio[GPLEV_OFFSET + is_gplev1] & (1 << (pin_number % 32))) == 0 ? 0 : 1);
}

static void send_status(CURL *curl) {
    char post_fields[100];

    snprintf(post_fields, 100, "latitude=%f&latitude=%f&airquality=%d&gvalue=%f",
    status->latitude,
    status->longitude,
    status->air_qual,
    status->g_value);

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        printf(stderr, "curl_easy_perform() failure: %s\n", curl_easy_strerror(res));
    }
}

void write_longitude (double new_long) {
    status->longitude = new_long;
}

void write_latitude (double new_lat) {
    status->latitude = new_lat;
}

void write_air_qual (int new_air_qual) {
    status->air_qual = new_air_qual;
}

void write_g_value (double new_g_value) {
    status->g_value = new_g_value;
}

int main( void ) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialise curl\n");
        return -1;
    }
    curl_easy_setopt(curl, CURLOPT_URL, DATA_ENDPOINT);


    //open the gpio memory in read-write mode
    int gpio_mem = open("/dev/gpiomem", O_RDWR);

    gpio = (u32*)mmap(
        NULL,
        BLOCK_SIZE,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        gpio_mem,
        0
    );


    FILE *fptr = fopen("log.txt", "a");
    log_file(fptr);

    if (gpio == MAP_FAILED) {
        puts("map failure");
        return -1;
    }

    set_IO(SMOKE_PIN_NO, INPUT);

    // here goes a loop that continually reads sensor data, logs it, and sends it to the webserver

    close(gpio_mem);

    return 0;
}
