#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../defs.h"
#include "../token.h"
#include "../map.h"
#include "../instruction_groups.h"
#include "../fde_cycle.h"
#include "../instructions/branch.h"
#include "branch.h"
#include "../utilities.h"
#include "../mnemonics.h"
#include "../linked_list.h"
#include "single_dt.h"

// typedef struct {
//     u8 sf       : 1;
//     u8 U        : 1;
//     u8 L        : 1;
//     i16 offset  : 12;
//     u8 xn       : 5;
//     u8 rt       : 5;
// } Single_DT;

int extract_reg(char *reg)
{
    reg++;
    return strtol(reg, NULL, 10);
}


void check_addrmode(Node* tokens, Single_DT *instr, Node* check)
{


    // next will be ] 
    Node* next = linkedlist_advance(check);
    Token check_token = check->token;

    switch(check_token.type)
    {
        
        case token_is_rbrace:
            // we have another immediate after ]
            
            if(next == NULL)
            {
                //zero unassigned offset
                instr->offset = 0b0;
                instr->U      = 1;
            }

            else
            {
                // post-indexed
                int simm9 = next->token.value.int_literal;
                instr->U      = 0;
                u8 I      = 0b0;
                instr->offset = 0b0;
            
            }
        break;

        case token_is_int_literal:
        // unsigned offset
        if( next->next == NULL)
        {
            instr->U      = 1;
            int imm12 = check_token.value.int_literal;
            instr->offset = imm12;
        }

        // pre indexed (! at the end)
        else 
        {
            instr->U      = 0;
            int simm = check_token.value.int_literal;
            u8 I =1;
        }

        break;

        // register offset
        case token_is_reg:
            // xm is the offset
            int xm = extract_reg(check_token.value.reg);

        break;

        default:
        break;
    }
}


u32 parse_singledt(Node* tokens, Strmap *symbol_table)
{
    Single_DT instr;
    int mnemonic = linkedlist_get(tokens, 0).value.mnemonic;
    Node* rt_node     = linkedlist_advance(tokens);
    char* rt     = rt_node->token.value.reg;
    char* xn     = linkedlist_get(tokens,3).value.reg;
    
    // either a int or a ]
    Node* check    = 
    linkedlist_advance(linkedlist_advance(linkedlist_advance(rt_node)));


    int rt_extract = extract_reg(rt);   
    int xn_extract = extract_reg(xn);
    instr.rt       = rt_extract;
    instr.sf       = (rt[0] == 'x');
    instr.xn       = xn_extract;

    if(mnemonic == LDR)
    {
        // L bit needs to be set 
        instr.L = LOAD;
    }
    else if(mnemonic == STR)
    {
        // L bit needs to be clear
        instr.L = STORE;
    }

    check_addrmode(tokens,&instr, check);

    return assemble_single_dt(instr);
}
