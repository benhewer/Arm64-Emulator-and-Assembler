#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>
#include <math.h>
#include <curl/curl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <pthread.h>
#include "../include/defs.h"
#include "GPIO_Reader.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int time_alive = 0;
int fd_i2c;
int fd_gps;
FILE *log_ptr;
CURL *curl;

volatile u32 *gpio;

Status_Data *status = &((Status_Data) {
    .longitude = 0.0,
    .latitude = 0.0,
    .air_qual = 0,
    .g_value = 0,
});

static void send_status_socket(int sock) {
    char buffer[256];

    snprintf(buffer, sizeof(buffer),
        "latitude=%f&longitude=%f&airquality=%d&gvalue=%f\n",
        status->latitude,
        status->longitude,
        status->air_qual,
        status->g_value);

    ssize_t sent = send(sock, buffer, strlen(buffer), 0);

    if (sent < 0) {
        perror("Socket send failed");
    }
}

enum fsel_type {
    INPUT,
    OUTPUT,
};

static double convert_ddmmm_to_degmins(double ddmmm) {
    double degrees = floor(ddmmm / 100);
    double minutes = ddmmm - degrees * 100;
    return degrees + minutes / 60;
}

static DoublePair parse_gga(char gga_str[1000]) {
    DoublePair coords = {0, 0};
    int comma_count = 0;
    char *end = NULL;
    bool north = 1;
    bool east = 1;
    char c;

    while ((end = strchr(gga_str, ',')) != NULL) {
        *end = '\0';

        switch (++comma_count) {
            case 3:
                sscanf(gga_str, "%lf", &coords.first);
                break;
            case 4:
                sscanf(gga_str, "%c", &c);
                north = c == 'N';
                break;
            case 5:
                sscanf(gga_str, "%lf", &coords.second);
                break;
            case 6:
                sscanf(gga_str, "%c", &c);
                east = c == 'E';
        }

        gga_str = end + 1;
    }

    coords.first = convert_ddmmm_to_degmins(coords.first);
    coords.second = convert_ddmmm_to_degmins(coords.second);

    if (!north) {
        coords.first *= -1;
    }

    if (!east) {
        coords.second *= -1;
    }

    return coords;
}

// returns latitude as first, longitude as second
static DoublePair read_gga(int fd_gps) {
    char buffer[GPS_SIZE];
    size_t r;
    int i = 0;
    DoublePair coords = {0, 0};

    while (1) {
        r = read(fd_gps, &buffer[i++], 1);
        if (r == 0) {
            break;
        } else if (r == -1) {
            fprintf(stderr, "GPS File Read error \n");
            break;
        }

        if (buffer[i-1] == '\n') {
            if (strncmp(buffer, "$GPGGA", 6) != 0) {
                continue;
            }
	    coords = parse_gga(buffer);
            strcpy(buffer, "");
            i = 0;
            return coords;
        }

    }
    return coords;
}

static void update_acceleration(int fd_i2c){
    double g_tot = 0;
    int count = 0;
    for(int i =0; i< 100; i++)
    {
        char data[6];

        // ensure we get all 6 outputs
        if(read(fd_i2c, data, 6) != 6)
        {
            fprintf(stderr, "Accelerometer read failure\n\n");
            return;
        }
        // x high stores high 8 bits, x low stores low 8 bits
        // bottom 4 bits are padding
        int16_t x = ((int16_t) (data[1] << 8) | data[0] >> 4);
        int16_t y = ((int16_t) (data[3] << 8) | data[2] >> 4);
        int16_t z = ((int16_t) (data[5] << 8) | data[4] >> 4);
        // ignore g=0 readings, these are anomalous
        if (x == 0 && y == 0 && z == 0) {
            continue;
        }

        // Convert from mg to g as LIS3DH is in +- 2g mode
        double x_g = x / FOUR_G_DIVISOR;
        double y_g = y / FOUR_G_DIVISOR;
        double z_g = z / FOUR_G_DIVISOR;

        // this g value will need to be normalised against real test data
        // as the sensor reading will not directly map to SI units
        double g = sqrt(x_g*x_g + y_g*y_g + z_g*z_g);
	if (g < 0.7) {
	    continue;
	}
        count++;
        g_tot += g;

    }
    status->g_value = g_tot / count;
}

static void log_file(FILE *log_ptr) {
    time_t t = time(NULL);
    struct tm *local_t = localtime(&t);
    fprintf(log_ptr, "%04d-%02d-%02d %02d:%02d:%02d ",
        local_t->tm_year + 1900,
        local_t->tm_mon + 1,
        local_t->tm_mday,
        local_t->tm_hour,
        local_t->tm_min,
        local_t->tm_sec);
    fprintf(log_ptr, "Lat: %f Long: %f AirQuality: %d GValue: %f\n",
        status->latitude,
        status->longitude,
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
    // returns 1 when DOUT for MQ135 is 1
    return ((gpio[GPLEV_OFFSET + is_gplev1] & (1 << (pin_number % 32))) == 0);
}

static void send_status(CURL *curl, int sock) {
    char post_fields[150];

    // load fields of POST request
    snprintf(post_fields, 150, "latitude=%f&longitude=%f&gasStatus=%d&gValue=%f",
    status->latitude,
    status->longitude,
    status->air_qual,
    status->g_value);

    // set fields of POST request
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);

    // perform post requst
    CURLcode res = curl_easy_perform(curl);

    // log to stderr if POST failed
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failure: %s\n", curl_easy_strerror(res));
    }

    send_status_socket(sock);
}

//these functions write the respective value
// to the global Status_Data struct
static void write_longitude (double new_long) {
    status->longitude = new_long;
}

static void write_latitude (double new_lat) {
    status->latitude = new_lat;
}

static void write_air_qual (int new_air_qual) {
    status->air_qual = new_air_qual;
}

static void *thread_handle_airqual(void *data) {
    while (1) {
        write_air_qual(gpio_read_level(SMOKE_PIN_NO));
        sleep(READ_AIR_GAP_SIZE);
    }
    return NULL;
}

static void *thread_handle_gps(void *data) {
    DoublePair lat_long;
    while (1) {
        lat_long = read_gga(fd_gps);
        write_latitude(lat_long.first);
        write_longitude(lat_long.second);
        sleep(READ_GPS_GAP_SIZE);
    }
   return NULL; // not reached
}

static void *thread_handle_accel(void *data) {
    while (1) {
        update_acceleration(fd_i2c);
        sleep(READ_ACCEL_GAP_SIZE);
    }
   return NULL; // not reached
}

static void *thread_handle_log(void *data) {
    while (1) {
        log_file(log_ptr);
        sleep(LOG_GAP_SIZE);
    }
    return NULL; // not reached
}

static void *thread_handle_curl(void *data) {
   int sock = socket(AF_INET, SOCK_STREAM, 0);

   struct sockaddr_in server_addr = {0};
   server_addr.sin_family = AF_INET;
   server_addr.sin_port = htons(6969);
   inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);
   
   if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    puts("connect failed");
    close(sock);
    return NULL;
   }

    if (sock < 0) {
        puts("Socket creation failed");
        return NULL;
    }

   while (1) {
	send_status(curl, sock);
	sleep(SEND_GAP_SIZE);
   }
  return NULL; //not reached
}

int main( void ) {
    // first initialise cURL
    curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Failed to initialise curl\n");
        return -1;
    }
    curl_easy_setopt(curl, CURLOPT_URL, DATA_ENDPOINT);

    // now initialise GPS data reading
    fd_gps = open(GPS_PATH, O_RDONLY);

    if (fd_gps == -1) {
        fprintf(stderr, "Unable to open GPS data file %s\n", GPS_PATH);
        return EXIT_FAILURE;
    }

    // now initialise reading from the accelerometer
    // opens I2C device for bus 1
    fd_i2c = open("/dev/i2c-1", O_RDWR);

    if(fd_i2c < 0) {
        fprintf(stderr, "Failed to open I2C device\n");
        return EXIT_FAILURE;
    }

    // sets slave address
    if(ioctl(fd_i2c, I2C_SLAVE, LIS3DH_ADDR)< 0) {
        fprintf(stderr, "Failed to initialise I2C slave address\n");
        close(fd_i2c);
        return EXIT_FAILURE;

    }

    // configuring the sensors for accelerometer
    //5khz
    u8 config1[2] = {CTRL_REG1 , CTRL_REG1_FLAG};
    write(fd_i2c, config1, 2);

    // +- 2g with high resolution mode
    u8 config4[2] = {CTRL_REG4, CTRL_REG4_FLAG};
    write(fd_i2c, config4, 2);

    // sets the register pointer to OUT_X_L
    char reg = (char) (OUT_X_L | OUT_X_L_FLAG);
    write(fd_i2c, &reg, 1);

    // for reading GPIO pins for the MQ-135 sensor
    // open the gpio memory in read-write mode
    int gpio_mem = open("/dev/gpiomem", O_RDWR);

    gpio = (u32*)mmap(
        NULL,
        BLOCK_SIZE,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        gpio_mem,
        0
    );

    if (gpio == MAP_FAILED) {
        fprintf(stderr, "GPIO map failure\n");
        close(gpio_mem);
        return -1;
    }

    // initialise the log file
    log_ptr = fopen("log.txt", "a");

    // set the smoke pin to be an input
    set_IO(SMOKE_PIN_NO, INPUT);


    // create threads for each attribute of the state
    pthread_t thread_air_id;
    pthread_t thread_gps_id;
    pthread_t thread_acc_id;
    pthread_t thread_log_id;
    pthread_t thread_curl_id;

    pthread_create(&thread_air_id, NULL, thread_handle_airqual, NULL);
    pthread_create(&thread_gps_id, NULL, thread_handle_gps, NULL);
    pthread_create(&thread_acc_id, NULL, thread_handle_accel, NULL);
    pthread_create(&thread_log_id, NULL, thread_handle_log, NULL);
    pthread_create(&thread_curl_id, NULL, thread_handle_curl, NULL);

    // the program should never naturally exit

    pthread_join(thread_log_id, NULL);
    close(gpio_mem);

    return 0;
}
