#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <stdbool.h>
#include <math.h>
#include "read_gps.h"

static double convert(double ddmmm) {
    double degrees = floor(ddmmm / 100);
    double minutes = ddmmm - degrees * 100;
    return degrees + minutes / 60;
}

DoublePair parse_gga(char gga_str[1000]) {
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

    coords.first = convert(coords.first);
    coords.second = convert(coords.second);

    if (!north) {
        coords.first *= -1;
    }

    if (!east) {
        coords.second *= -1;
    }

    return coords;
}
