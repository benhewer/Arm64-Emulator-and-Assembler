#include <stdio.h>
#include <string.h>
#include "token.h"

// Functions for constructing different types of Token

Token make_reg(char* reg) {
    Token t;
    t.type = token_is_reg;
    t.value.reg = strdup(reg);
    return t;
}

Token make_mnemonic(int mnemonic) {
    Token t;
    t.type = token_is_mnemonic;
    t.value.mnemonic = mnemonic;
    return t;
}

Token make_directive(char* directive) {
    Token t;
    t.type = token_is_directive;
    t.value.directive = strdup(directive);
    return t;
}

Token make_label(char* label) {
    Token t;
    t.type = token_is_label;
    t.value.label = strdup(label);
    return t;
}

Token make_int_literal(int literal) {
    Token t;
    t.type = token_is_int_literal;
    t.value.int_literal = literal;
    return t;
}

Token make_lbrace(void) {
    Token t;
    t.type = token_is_lbrace;
    return t;
}

Token make_rbrace(void) {
    Token t;
    t.type = token_is_rbrace;
    return t;
}

Token make_exclmark(void) {
    Token t;
    t.type = token_is_exclmark;
    return t;
}


void print_token(Token t) {
    switch (t.type) {
        case token_is_reg:
        printf("%s", t.value.reg);
        break;
    case token_is_mnemonic:
        printf("%x", t.value.mnemonic);
        break;
    case token_is_directive:
        printf("%s", t.value.directive);
        break;
    case token_is_int_literal:
        printf("%x", t.value.int_literal);
        break;
    case token_is_label:
        printf("%s", t.value.label);
        break;
    case token_is_lbrace:
        printf("[");
        break;
    case token_is_rbrace:
        printf("]");
        break;
    default:
        printf("No string for this");
        break;
    }
}
