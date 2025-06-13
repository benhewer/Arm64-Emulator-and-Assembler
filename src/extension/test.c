#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    double first;
    double second;
} DoublePair;

DoublePair parse_gga(char gga_str[1000]) {
    DoublePair coords = {0, 0};
    int comma_count = 0;
    char *end = NULL;

    while ((end = strchr(gga_str, ',')) != NULL) {
        *end = '\0';
        comma_count++;

        if (comma_count == 3) {
            sscanf(gga_str, "%lf", &coords.first);
        } else if (comma_count == 5) {
            sscanf(gga_str, "%lf", &coords.second);
        }
        
        gga_str = end + 1;
    }

    return coords;
}

int main(void) {
    char gga[1000] = "$GPGGA,061831.000,353252.54252,N,11403.2422,E,2,07,1.1,144.0,M,-2.2,M,4.8,0000*60";
    
    DoublePair coords = parse_gga(gga);
    
    printf("Latitude: %.4f\n", coords.first);
    printf("Longitude: %.4f\n", coords.second);

    return 0;
}
