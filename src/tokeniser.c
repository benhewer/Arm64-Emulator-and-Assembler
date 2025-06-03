#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <token.h>

#define STR_NULL(str) str[0] == '\0'
#define CONCAT(str, char) strncat(str, &char, 1)
#define STR_EQ(a, b) strcmp(a, b) == 0

// PRE: line is correct assembly code
Token* tokenize(char* line) {
    int curr_token = 0;
    Token* tokens;
    char* word;
    while (line != '\0') {
        char first = check_char(line);
        switch(first) {
            // space or comma, end of word
            case ' ':
            // intentional fallthrough, same case
            case ',':
                if (!STR_NULL(word)) {
                    // if word is reg, mnem, literal, or dir
                    tokens[curr_token] = word_to_token(word);
                    curr_token++;
                }
                break;
            // word is a label
            case ':':
                tokens[curr_token] = make_label(word);
                curr_token++;
                break;
            case '[':
                tokens[curr_token] = make_lbrace();
                curr_token++;
                break;
            case ']':
                tokens[curr_token] = make_rbrace();
                curr_token++;
                break;
            case '!':
                tokens[curr_token] = make_exclmark();
                break;
            // first is a letter or number to add
            default:
                CONCAT(word, first);
                break;
        }
    }
}

// convert word to token
Token word_to_token(char* word) {
    // if word is in the mnemonic_tree i.e. is a mnemonic
    if (strmap_get(mnemonic_tree, word) != -1) {
        int mnemonic = strmap_get(mnemonic_tree, word);
        return make_mnemonic(mnemonic);
    }
    // if word is directive
    if (word[0] == '.') {
        char* directive = word + 1;
        return make_directive(directive);
    }
    // if word is int_literal
    if (isdigit(word[0])) {
        int int_literal = atio(word);
        return make_int_literal(int_literal);
    }
    // if word is register
    if (word[0] == 'w' || word[0] == 'x') {
        // represents the number of register or letters for
        // special register like zr or sp
        char* identifier = word + 1;
        // if reg is x0..x9, w0..w9
        if (strlen(identifier) == 1 && isdigit(identifier[0]) ||
        strlen(identifier) == 2 && 
        // if reg is x10..x99, w10, w99
            (isdigit(identifier[0]) && isdigit(identifier[1]) ||
        // if reg is xsp, xzr, wsp, wzr
            STR_EQ(identifier, "sp") || STR_EQ(identifier, "zr"))) {
                return make_reg(word);
            }
    }
    // otherwise, must be non-int literal (i.e. label)
    return make_label(word);
}

// checks first char and removes from string
char check_char(char* str) {
    char to_return = str[0];
    str++;
    return to_return;
}