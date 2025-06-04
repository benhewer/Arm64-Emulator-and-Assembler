#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "token.h"
#include "mnemonics.h"
#include "map.h"
#include "parse/branch.h"
#include "linked_list.h"

#define MAX_LABEL_LEN 64
#define MAX_LINE_LEN 1024

int main(void) {
    int base_addr = 0xc;
    Strmap *symbol_table = make_empty_strmap();
    
    Node *tokens = create_linked_list();
    tokens = linkedlist_add(tokens, make_mnemonic(BNE));
    tokens = linkedlist_add(tokens, make_int_literal(0x14));

    u32 instr = parse_branch(tokens, symbol_table, base_addr);
    printf("instr: %x\n", instr);
    return 0;
}
