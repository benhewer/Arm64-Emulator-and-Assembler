#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "map.h"
#include "token.h"
#include "tokeniser.h"
#include "utilities.h"

// convert word to token
static Token word_to_token(char* word, Strmap* mnemonic_tree) {
    // if word is in the mnemonic_tree i.e. is a mnemonic
    if (strmap_get(mnemonic_tree, word) != -1) {
        int mnemonic = strmap_get(mnemonic_tree, word);
        return make_mnemonic(mnemonic);
    }

    u32 int_literal;

    // if word is directive
    if (word[0] == '.') {
        char* directive = word + 1;
        return make_directive(directive);
    }
    // if word is int_literal (directive number)
    if (isdigit(word[0])) {
        int_literal = strtol(word, NULL, 0);
        return make_int_literal(int_literal);
    }
    // if word is int_literal (immediate)
    if (word[0] == '#') {
        char* number = word + 1;
        int_literal = strtol(number, NULL, 0);
        return make_int_literal(int_literal);
    // if word is a hexadecimal literal
    } else if (sscanf(word, "0x%x", &int_literal) == 1) {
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
            str_eq(identifier, "sp") || str_eq(identifier, "zr")))) {
                return make_reg(word);
            }
    }
    // otherwise, must be non-int literal (i.e. label)
    return make_label(word);
}

// checks first char and removes from string
static char check_char(char** str) {
    char to_return = **str;
    (*str)++;
    return to_return;
}

static char* concat(char* str, char ch) {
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

// PRE: line is correct assembly code
Node* tokenise(char* line, Strmap* mnemonic_tree) {
    Node* tokens = create_linked_list();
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
                    tokens = linkedlist_add(tokens, word_to_token(word, mnemonic_tree));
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
                tokens = linkedlist_add(tokens, make_label(word));
                word = "";
                break;
            case '[':
                tokens = linkedlist_add(tokens, make_lbrace());
                word = "";
                break;
            case ']':
                // to add word to tokens if there is one built up
                if (!STR_NULL(word)) {
                    tokens = linkedlist_add(tokens, word_to_token(word, mnemonic_tree));
                }
                tokens = linkedlist_add(tokens, make_rbrace());
                word = "";
                break;
            case '!':
                tokens = linkedlist_add(tokens, make_exclmark());
                word = "";
                break;
            // first is a letter or number to add
            default:
                word = concat(word, first);
                break;
        }
    }
}
