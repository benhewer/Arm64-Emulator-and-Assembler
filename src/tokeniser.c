#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "map.h"
#include "token.h"
#include "mnemonics.h"


#define STR_NULL(str) str[0] == '\0'
#define STR_EQ(a, b) strcmp(a, b) == 0

Token* tokenise(char* line);
Token word_to_token(char* word);
char check_char(char** str);
char* concat(char* str, char ch);

// PRE: line is correct assembly code
Token* tokenise(char* line) {
    int curr_token = 0;
    // TODO: change this, 100 is arbitrary
    Token* tokens = (Token*) malloc(100);
    // might be unsafe to do this
    char* word = "";
    while (1) {
        char first = check_char(&line);
        switch(first) {
            // space, comma, or end of string (end of word)
            case ' ':
            // intentional fallthrough, same case
            case ',':
            // intentional fallthrough, same case
            case '\0':
                if (!STR_NULL(word)) {
                    // if word is reg, mnem, literal, or dir
                    tokens[curr_token] = word_to_token(word);
                    curr_token++;
                    word = "";
                }
                // EXIT POINT OF FUNCTION
                // when line is empty and the final token
                // has been added
                if (first == '\0') {
                    return tokens;
                }
                break;
            // word is a label
            case ':':
                tokens[curr_token] = make_label(word);
                curr_token++;
                word = "";
                break;
            case '[':
                tokens[curr_token] = make_lbrace();
                curr_token++;
                word = "";
                break;
            case ']':
                // to add word to tokens if there is one built up
                tokens[curr_token] = word_to_token(word);
                curr_token++;
                tokens[curr_token] = make_rbrace();
                curr_token++;
                word = "";
                break;
            case '!':
                tokens[curr_token] = make_exclmark();
                curr_token++;
                word = "";
                break;
            // first is a letter or number to add
            default:
                word = concat(word, first);
                break;
        }
    }
}

// convert word to token
Token word_to_token(char* word) {
    Strmap* mnemonic_tree = build_instruction_tree();

    // if word is in the mnemonic_tree i.e. is a mnemonic
    if (strmap_get(mnemonic_tree, word) != -1) {
        int mnemonic = strmap_get(mnemonic_tree, word);
        strmap_free(mnemonic_tree);
        return make_mnemonic(mnemonic);
    }
    // if word is directive
    if (word[0] == '.') {
        char* directive = word + 1;
        return make_directive(directive);
    }
    // if word is int_literal (immediate)
    if (word[0] == '#') {
        char* number = word + 1;
        int int_literal = atoi(number);
        return make_int_literal(int_literal);
    }
    // if word is register
    if (word[0] == 'w' || word[0] == 'x') {
        // represents the number of register or letters for
        // special register like zr or sp
        char* identifier = word + 1;
        // if reg is x0..x9, w0..w9
        if ((strlen(identifier) == 1 && isdigit(identifier[0])) ||
        (strlen(identifier) == 2 && 
        // if reg is x10..x99, w10, w99
            ((isdigit(identifier[0]) && isdigit(identifier[1])) ||
        // if reg is xsp, xzr, wsp, wzr
            STR_EQ(identifier, "sp") || STR_EQ(identifier, "zr")))) {
                return make_reg(word);
            }
    }
    // otherwise, must be non-int literal (i.e. label)
    return make_label(word);
}

// checks first char and removes from string
char check_char(char** str) {
    char to_return = **str;
    (*str)++;
    return to_return;
}

char* concat(char* str, char ch) {
    size_t length = strlen(str);
    // +1 for 'ch', +1 for '\0'
    char* new = malloc(length + 2);
    // malloc error
    if (!new) return NULL;

    strcpy(new, str);
    new[length] = ch;
    new[length + 1] = '\0';
    return new;
}

int main() {
    // FIX HEX PROBLEMSSS!!!!!!!!!!!
    Token* tokens = tokenise("movk x6, #0x8000, lsl #32");
    for (int i = 0; i < 6; i++) {
        print_token(tokens[i]);
        printf(" ");
    }
    puts("");
    return 0;
}