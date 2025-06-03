#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "defs.h"
#include "token.h"
#include "map.h"
#include "instruction_groups.h"
#include "fde_cycle.h"
#include "instructions/branch.h"

#define MAX_LABEL_LEN 64
#define MAX_LINE_LEN 1024

#define str_eq(a, b) strcmp(a, b) == 0

u32 parse_literal(Token token, Strmap *symbol_table) {
    switch (token.type) {
        case token_is_label:
            return strmap_get(symbol_table, token.value.label);
        case token_is_int_literal:
            return token.value.int_literal;
        default:
            // Error !!!
            return -1;
    }
}

u32 parse_branch(Token *tokens, Strmap *symbol_table, int base_addr) {
    Branch instr;
    char *mnemonic = tokens[0].value.mnemonic;

    Strmap *BRANCH_COND_MAP = strmap_add(NULL, "eq", BRANCH_EQ);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "ne", BRANCH_NE);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "ge", BRANCH_GE);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "lt", BRANCH_LT);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "gt", BRANCH_GT);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "le", BRANCH_LE);
    BRANCH_COND_MAP = strmap_add(BRANCH_COND_MAP, "al", BRANCH_AL);

    if (str_eq(mnemonic, "br")) {
        int reg_index = atoi(tokens[1].value.reg + 1);
        printf("reg_index: %d", reg_index);
        u32 operand = place(0x87C0, 10, 25) | place(reg_index, XN_START, XN_END);
        instr.flag = BRANCH_REGISTER;
        instr.operand = operand;
    } else if (str_eq(mnemonic, "b")) {
        instr.flag = BRANCH_UNCONDITIONAL;
        instr.operand = parse_literal(tokens[1], symbol_table);
    } else {
        // b.cond
        instr.flag = BRANCH_CONDITIONAL;
        char *cond_str = strchr(mnemonic, '.') + 1;
        int cond = strmap_get(BRANCH_COND_MAP, cond_str);
        int simm19 = parse_literal(tokens[1], symbol_table);
        int offset = (simm19 - base_addr) / WORD_SIZE;
        instr.operand = place(offset, SIMM19_START, SIMM19_END) | place(cond, 0, 4);
    }

    return assemble_branch(instr);
}

int main(void) {
    int base_addr = 0x0;
    Strmap *symbol_table = make_empty_strmap();
    Token tokens[] = {make_mnemonic("b.al"), make_int_literal(0x8)};
    u32 instr = parse_branch(tokens, symbol_table, base_addr);
    printf("instr: %x\n", instr);
    return 0;
}
