#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "defs.h"
#include "token.h"
#include "map.h"
#include "instruction_groups.h"
#include "instructions/branch.h"
#include "mnemonics.h"
#include "linked_list.h"
#include "parse/single_dt.h"

u8 extract_reg(char *reg) {
    return (atoi(reg + 1));
}

static void check_addrmode(Node* tokens, Single_DT *instr, Node* check){
    // `next` is possibly a ] node, or null
    Node* next = linkedlist_advance(check);
    // check_token is the token immediately after the rt node, which determines the index type
    Token check_token = check->token;

    switch(check_token.type)
    {
        case token_is_rbrace:
            //pre: we have another immediate after ]
            
            if (next == NULL) {
                //zero unassigned offset
                instr->offset = 0;
                instr->U      = 1;
            }
            else {
                // post-indexed
                
                instr->U      = 0;
                i16 simm9  = next->token.value.int_literal;
                u16 offset_calc = (simm9 << P_OFFSET) | POST_OFFSET_FLAG;
                instr->offset = offset_calc & OFFSET_FLAG;    
            }
            break;

        case token_is_int_literal:
            if (next->next == NULL) {
                // unsigned offset
                
                instr->U = 1;
                int imm12 = check_token.value.int_literal;
                instr->offset = imm12 / ((instr->sf==0) ? WORD_SIZE:  2*WORD_SIZE);
            }

            else {
                // pre indexed (! at the end)
                instr->U = 0;
                i16 simm9  = check_token.value.int_literal;
                u16 offset_calc = (simm9 << P_OFFSET) | PRE_OFFSET_FLAG;
                instr->offset = offset_calc & OFFSET_FLAG;   
            }
            break;

        case token_is_reg: ;
                // register offset
                // xm is the offset
                instr->U = 0;
                u16 xm = extract_reg(check_token.value.reg);
                u16 offset = (xm << REG_OFFSET) | REG_FLAG;
                instr->offset = offset;
                break;

        default:
            // Error: should not occur as provided token list should be well-formed.
            // The assumptions about the type of a token in each position should be valid.
            break;
    }
}


u32 parse_single_dt(Node *tokens, Strmap *symbol_table, int base_addr) {
    Single_DT instr;
    int mnemonic = linkedlist_get(tokens, 0).value.mnemonic;
    
    Node* rt_node = linkedlist_advance(tokens);
    char* rt = rt_node->token.value.reg;

    Node *xn_node = linkedlist_advance(linkedlist_advance(rt_node));
    char* xn = xn_node->token.value.reg;

    // either a int or a ]
    Node* check = linkedlist_advance(xn_node);

    int rt_extract = extract_reg(rt);   
    int xn_extract = extract_reg(xn);

    instr.rt       = rt_extract;
    instr.sf       = (rt[0] == 'x');
    instr.xn       = xn_extract;

    // asserted that xn works

    if(mnemonic == LDR) {
        // L bit needs to be set 
        instr.L = 1;
    }
    else if(mnemonic == STR) {
        // L bit needs to be clear
        instr.L = 0;
    }

    check_addrmode(tokens,&instr, check);

    return assemble_single_dt(instr);
}


