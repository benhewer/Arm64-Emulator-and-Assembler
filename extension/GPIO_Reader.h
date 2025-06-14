#define GPIO_BASE 0x3F200000
#define BLOCK_SIZE 4096 // minimum page size for mmap
#define REG_SIZE 4
#define FSEL_SIZE 3
#define FSELS_PER_REG 10
#define FSEL_CLEAR(POS) ~(0x7 << POS)
#define FSEL_SET(IN_OUT, POS) (IN_OUT << POS)
#define PIN_FSEL_REG(PIN_NO) (PIN_NO / FSELS_PER_REG)
#define PIN_FSEL_SHIFT(PIN_NO) ((PIN_NO % FSELS_PER_REG) * FSEL_SIZE)
#define PIN_FSEL_ADDR(PIN_NO) (PIN_FSEL_SHIFT(PIN_NO) + PIN_FSEL_REG(PIN_NO))

// accelerometer constants
#define LIS3DH_ADDR     0x18
#define WHO_AM_I        0x0F
#define CTRL_REG1       0x20
#define CTRL_REG4       0x23
#define OUT_X_L         0x28
#define OUT_X_H         0x29
#define OUT_Y_L         0x2A
#define OUT_Y_H         0x2B
#define OUT_Z_L         0x2C
#define OUT_Z_H         0x2D

// GPIO Pin defines
#define GPLEV_OFFSET 13
#define SMOKE_PIN_NO 1

// cURL web server addr
#define DATA_ENDPOINT "http://localhost:5000/data"

// pause size for reading loop
#define LOG_GAP_SIZE 5
#define READ_GAP_SIZE 0.25

// gps usb data
#define GPS_PATH "/tmp/gps_data_pipe"
#define GPS_SIZE     1000

typedef struct {
    double first;
    double second;
} DoublePair;

DoublePair parse_gga(char gga_str[1000]);

//these functions write the respective value
// to the global Status_Data struct
void write_longitude (double new_long);
void write_latitude (double new_lat);
void write_air_qual (int new_air_qual);
void write_g_value (double new_g_value);
