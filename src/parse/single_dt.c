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
#include "../mnemonic_tree.h"

u8 extract_reg(char *reg)
{
    // reg++;
    // return strtol(reg, NULL, 10);
    return (atoi(reg + 1));
}


void check_addrmode(Node* tokens, Single_DT *instr, Node* check)
{

    printf("Load: %d \n", instr->L);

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
                instr->offset = 0;
                instr->U      = 1;
            }

            else
            {
                instr->U      = 0;
                // post-indexed
                i16 simm9  = next->token.value.int_literal;
                u16 offset_calc = (simm9 << 2) | 0x1;
                instr->offset = offset_calc;    
            }
        break;

        case token_is_int_literal:
        // unsigned offset
        if( next->next == NULL)
        {
            instr->U      = 1;
            int imm12 = check_token.value.int_literal;
            // in 64 bit variant offset = imm12*8
            imm12     = instr->sf ? imm12*8 : imm12 * 4;
            instr->offset = imm12;
        }

        // pre indexed (! at the end)
        else 
        {
            instr->U      = 0;
            i16 simm9  = next->token.value.int_literal;
            u16 offset_calc = (simm9 << 2) | 0x3;
            instr->offset = offset_calc;   
        }

        break;

        // register offset
        case token_is_reg:{
                printf("hello?\n");
                // xm is the offset
                u16 xm = extract_reg(check_token.value.reg);
                printf("%d\n", xm);
                u16 offset = (xm << 6) | 0x81a;
                printf("%d\n", offset);
                instr->offset = offset;
        }
        break;

        default:
        break;
    }
}


Single_DT parse_singledt(Node* tokens, Strmap *symbol_table, int base_addr)
{
    
    Single_DT instr;
    int mnemonic   = linkedlist_get(tokens, 0).value.mnemonic;

    printf("%d", mnemonic);
    
    Node* rt_node  = linkedlist_advance(tokens);
    char* rt     = rt_node->token.value.reg;

    Node *xn_node     = linkedlist_advance(linkedlist_advance(rt_node));
    char* xn     = xn_node->token.value.reg;


    // either a int or a ]
    Node* check    = 
    linkedlist_advance(xn_node);

    int rt_extract = extract_reg(rt);   
    int xn_extract = extract_reg(xn);

    instr.rt       = rt_extract;
    instr.sf       = (rt[0] == 'x');
    instr.xn       = xn_extract;

    // asserted that xn works

    printf("%d \n", mnemonic);
    print_token(linkedlist_get(tokens, 0));
    printf("%d \n", linkedlist_get(tokens, 0).value.mnemonic);
    if(mnemonic == LDR)
    {
        // L bit needs to be set 
        instr.L = 1;
    }
    else if(mnemonic == STR)
    {
        // L bit needs to be clear
        instr.L = 0;
    }

    //check_addrmode(tokens,&instr, check);
    Node* next = linkedlist_advance(check);
    Token check_token = check->token;

    print_token(check_token);

    switch(check_token.type)
    {
        
        case token_is_rbrace:
            // we have another immediate after ]
            
            if(next == NULL)
            {
                //zero unassigned offset
                instr.offset = 0;
                instr.U      = 1;
            }

            else
            {
                instr.U      = 0;
                // post-indexed
                i16 simm9  = next->token.value.int_literal;
                u16 offset_calc = (simm9 << 2) | 0x1;
                instr.offset = offset_calc;    
            }
        break;

        case token_is_int_literal:
        // unsigned offset
        if( next->next == NULL)
        {
            instr.U      = 1;
            int imm12 = check_token.value.int_literal;
            // in 64 bit variant offset = imm12*8
            imm12     = instr.sf ? imm12*8 : imm12 * 4;
            instr.offset = imm12;
        }

        // pre indexed (! at the end)
        else 
        {
            instr.U      = 0;
            i16 simm9  = next->token.value.int_literal;
            u16 offset_calc = (simm9 << 2) | 0x3;
            instr.offset = offset_calc;   
        }

        break;

        // register offset
        case token_is_reg:{
                printf("hello?\n");
                // xm is the offset
                u16 xm = extract_reg(check_token.value.reg);
                printf("%d\n", xm);
                u16 offset = (xm << 6) | 0x81a;
                printf("%d\n", offset);
                instr.offset = offset;
        }
        break;

        default:
        break;
    }


    linkedlist_free(tokens);
    printf("%d", instr.L);
    return instr;
}


