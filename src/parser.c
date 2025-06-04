#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "token.h"
#include "mnemonics.h"
#include "map.h"
#include "parse/branch.h"
#include "parse/single_dt.h"
#include "linked_list.h"
#include "tokeniser.h"
#include "mnemonic_tree.h"

#define MAX_LABEL_LEN 64
#define MAX_LINE_LEN 1024

int main(void) {
    int base_addr = 0xc;
    printf("hello?");
    Strmap *symbol_table = build_instruction_tree();
    
    //Node *tokens = create_linked_list();
    // tokens = linkedlist_add(tokens, make_mnemonic(BNE));
    // tokens = linkedlist_add(tokens, make_int_literal(0x14));
   
        // tokens = linkedlist_add(tokens, make_mnemonic(LDR));
    // tokens = linkedlist_add(tokens, make_reg("x20"));
    // tokens = linkedlist_add(tokens, make_lbrace());
    // tokens = linkedlist_add(tokens, make_reg("x5"));
    // tokens = linkedlist_add(tokens, make_reg("x15"));
    // tokens = linkedlist_add(tokens, make_rbrace());

    Node *tokens = tokenise("ldr x20, [x5, x15]", symbol_table);



    printf("seg?");
    //u32 instr = parse_branch(tokens, symbol_table, base_addr);
    u32 instr  = assemble_single_dt(parse_singledt(tokens,symbol_table,base_addr));

    printf("instr: %x\n", instr);

    return 0;
}
