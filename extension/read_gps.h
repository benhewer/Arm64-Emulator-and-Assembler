#define GPS_PATH "/tmp/gps_data_pipe"
#define SIZE     1000

typedef struct {
    double first;
    double second;
} DoublePair;

DoublePair parse_gga(char gga_str[1000]);
