// A variant record for Token

typedef enum { 
    token_is_reg,
    token_is_mnemonic,
    token_is_directive,
    token_is_label,
    token_is_int_literal,
    token_is_lbrace,
    token_is_rbrace
} Tokentype;

typedef union {
    char* reg;
    Mnemonic mnemonic;
    char* directive;
    char* label;
    int int_literal;
} Tokenvalue;

typedef struct {
    Tokentype type;
    Tokenvalue value;
} Token;

Token make_reg(char* reg) {
    Token t;
    t.type = token_is_reg;
    t.value.reg = reg;
    return t;
}

Token make_reg(char* reg);
Token make_mnemonic(Mnemonic mnemonic);
Token make_directive(char* directive);
Token make_label(char* label);
Token make_int_literal(int literal);
Token make_lbrace();
Token make_rbrace();

typedef enum {
    add, adds, sub, subs,
    cmp, cmn,
    neg, negs,
    and_, ands, bic, bics, 
    eor, orr, eon, orn,
    tst,
    movk, movn, movz,
    mov,
    mvn,
    madd, msub,
    mul, mneg,
    b, bcond,
    br,
    str, ldr
} Mnemonic;