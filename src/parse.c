#include "linked_list.h"
#include "map.h"
#include "defs.h"
#include "parse.h"
#include "parse/dp_reg.h"
#include "parse/dp_imm.h"
#include "parse/load_lit.h"
#include "parse/single_dt.h"
#include "mnemonics.h"

u32 parse_dp(Node *tokens, Strmap *symbol_table, int base_addr) {
    // base_addr is unused

    // just deals with [add|sub][s]

    Token reg_or_imm;

    switch (linkedlist_len(tokens)) {
        case 3:
        case 5:
            reg_or_imm = linkedlist_get(tokens, 2);
            break;
        default:
            reg_or_imm = linkedlist_get(tokens, 3);
    }

    if (reg_or_imm.type == token_is_reg) {
        return parse_dp_reg(tokens, symbol_table, 0);
    } else if (reg_or_imm.type == token_is_int_literal) {
        return parse_dp_imm(tokens, symbol_table, 0);
    }

    return 0;
}

u32 parse_sdt_ll(Node *tokens, Strmap *symbol_table, int base_addr) {
    // Single Data Transfer: <ldr/str> rt , <address>
    // Load Literal: <ldr/str< rt, <literal>
    // A literal is either #n or a label

    int operand_type = tokens->next->next->token.type;

    if (operand_type == token_is_label || operand_type == token_is_int_literal) {
        return parse_load_lit(tokens, symbol_table, base_addr);
    } else {
        return parse_single_dt(tokens, symbol_table, base_addr);
    }

    return 0;
}

u32 parse(Node *tokens, Strmap *symbol_table, int base_addr, ParseFunc *parse_map) {
    // 3 cases: instruction, directive or a label
    ParseFunc parse_func;

    switch (tokens->token.type) {
        case token_is_mnemonic:
            parse_func = parse_map[tokens->token.value.mnemonic];
            return (*parse_func)(tokens, symbol_table, base_addr);
        case token_is_directive:
            return tokens->next->token.value.int_literal;
        case token_is_label:
            break;
        default:
            // Shouldn't reach here
            break;
    }

    return 0;
}
