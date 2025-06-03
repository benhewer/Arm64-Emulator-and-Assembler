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
    // TODO: make this an enum with all instructions
    char* mnemonic;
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

Token make_mnemonic(char* mnemonic) {
    Token t;
    t.type = token_is_mnemonic;
    t.value.mnemonic = mnemonic;
    return t;
}

Token make_directive(char* directive) {
    Token t;
    t.type = token_is_directive;
    t.value.directive = directive;
    return t;
}

Token make_label(char* label) {
    Token t;
    t.type = token_is_label;
    t.value.label = label;
    return t;
}

Token make_int_literal(int literal) {
    Token t;
    t.type = token_is_int_literal;
    t.value.int_literal = literal;
    return t;
}

Token make_lbrace() {
    Token t;
    t.type = token_is_lbrace;
    return t;
}

Token make_rbrace() {
    Token t;
    t.type = token_is_rbrace;
    return t;
}