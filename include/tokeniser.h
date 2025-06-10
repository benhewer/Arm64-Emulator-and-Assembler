#include "linked_list.h"
#include "map.h"

#define STR_NULL(str) (str[0] == '\0')
#define STR_EQ(a, b) (strcmp(a, b) == 0)

Node *tokenise(char *line, Strmap *mnemonic_tree);
Token word_to_token(char *word, Strmap *mnemonic_tree);
char check_char(char **str);
char *concat(char *str, char ch);
