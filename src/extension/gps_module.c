#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define GPS_PATH "/dev/ttyACM0"
#define SIZE     100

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
            printf("[%s]\n", buffer);
            strcpy(buffer, "");
            i = 0;
        }

    }

    close(fd);

    return EXIT_SUCCESS;
}
