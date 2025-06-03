#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "token.h"
#include "map.h"
#include "parse/branch.h"

#define MAX_LABEL_LEN 64
#define MAX_LINE_LEN 1024


int main(void) {
    int base_addr = 0x0;
    Strmap *symbol_table = make_empty_strmap();
    Token tokens[] = {make_mnemonic("b.al"), make_int_literal(0x8)};
    u32 instr = parse_branch(tokens, symbol_table, base_addr);
    printf("instr: %x\n", instr);
    return 0;
}
