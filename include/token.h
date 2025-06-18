#ifndef TOKEN_H
#define TOKEN_H

// A variant record for Token

typedef enum { 
    token_is_reg,
    token_is_mnemonic,
    token_is_directive,
    token_is_label,
    token_is_int_literal,
    token_is_lbrace,
    token_is_rbrace,
    token_is_exclmark
} Tokentype;

typedef union {
    char *reg;
    int mnemonic;
    char *directive;
    char *label;
    int int_literal;
} Tokenvalue;

typedef struct {
    Tokentype type;
    Tokenvalue value;
} Token;

// Functions used to create tokens
Token make_reg(char *reg);
Token make_mnemonic(int mnemonic);
Token make_directive(char *directive);
Token make_label(char *label);
Token make_int_literal(int literal);
Token make_lbrace(void);
Token make_rbrace(void);
Token make_exclmark(void);

// Prints a token for debugging purposes
void print_token(Token t);

#endif
