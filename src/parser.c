#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "defs.h"

#define MAX_LABEL_LEN 64
#define MAX_LINE_LEN 1024

#define str_eq(a, b) strcmp(a, b) == 0

u32 parse_branch(char opcode[1000], char operands[MAX_LINE_LEN]) {
    printf("opcode is [%s], %d\n", opcode, strcmp(opcode, "br"));
    if (str_eq(opcode, "br")) {
        int reg_idx;
        sscanf(operands, "X%d", &reg_idx);
        assert(reg_idx >= 0 && reg_idx <= 31);
    } 
}

u32 parse(char line[MAX_LINE_LEN]) {
    // PRE: line is non-empty
    char label_name[MAX_LABEL_LEN];
    int len = strlen(line);
    char line_end = line[len - 1];
    const char *delim = " ";

    if (line[0] == '.') {
        puts("directive");
        // we have a directive
    } else if (line_end == ':') {
        memcpy(label_name, line, len - 1); // Remove colon
        printf("ts a label: [%s]\n", label_name);
    } else {
        // we have an instruction

        // split by space

        char *operands;        
        char *opcode = strtok_r(line, delim, &operands);
        printf("opcode: [%s], saved: [%s]\n", opcode, operands);

        /* while (token != NULL) { */
            /* printf("[%s]\n", token); */
            /* token = strtok(NULL, " "); */
        /* } */

        parse_branch(opcode, operands);
    }

    return 0;
}

int main(void) {
    char line[MAX_LINE_LEN] = "br X16";
    parse(line);
    return 0;
}