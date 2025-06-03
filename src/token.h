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

Token make_mnemonic(char* mnemonic);
Token make_directive(char* directive);
Token make_label(char* label);
Token make_int_literal(int literal);
Token make_lbrace();
Token make_rbrace();