#include <stdio.h>
#include <string.h>
#include "defs.h"

#define MAX_LABEL_LEN 64

u32 parse(char *line) {
    // PRE: line is non-empty
    char label_name[MAX_LABEL_LEN];

    if (line[0] == '.') {
        puts("directive");
        // we have a directive
    } else if (line[strlen(line) - 1] == ':') {
        memcpy(label_name, line, strlen(line) - 1); // Remove colon
        printf("ts a label: [%s]\n", label_name);
    } else {
        // we have an instruction
    }

    return 0;
}

int main(void) {
    parse("");
    return 0;
}