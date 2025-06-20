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
#define LIS3DH_ADDR         0x18
#define CTRL_REG1           0x20
#define CTRL_REG4           0x23
#define OUT_X_L             0x28

// changed sampling rate to 5khz
#define CTRL_REG1_FLAG      0x9F
#define CTRL_REG4_FLAG      0x18
#define OUT_X_L_FLAG        0x80
#define FOUR_G_DIVISOR      8190.0

// GPIO Pin defines
#define GPLEV_OFFSET 13
#define SMOKE_PIN_NO 11

// cURL web server addr
#define SERVER_ADDR    "146.169.52.81"
#define DATA_ENDPOINT "http://ash01.doc.ic.ac.uk:5000/data"

// pause size for reading loop
#define LOG_GAP_SIZE 5
#define READ_AIR_GAP_SIZE 3 
#define READ_GPS_GAP_SIZE 1.5
#define READ_ACCEL_GAP_SIZE 1
#define SEND_GAP_SIZE 2

// gps usb data
#define GPS_PATH "/tmp/gps_data_pipe"
#define GPS_SIZE     1000

typedef struct {
    double first;
    double second;
} DoublePair;

typedef struct {
    double longitude;
    double latitude;
    int air_qual;
    double g_value;
} Status_Data;

