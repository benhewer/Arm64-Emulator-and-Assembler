#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define make_empty_strmap() NULL

typedef struct Strmap {
    char *key;
    int val;
    struct Strmap *left;
    struct Strmap *right;
} Strmap;

Strmap *strmap_add(Strmap *tree, char *key, int val);
// Adds a given (key, val) to the given tree.
// if already present, ignore new value.

int strmap_get(Strmap *tree, char *key);
// Returns the value associated with a key.
// Returns NULL if the key is not in the tree .

void strmap_dump(Strmap *tree);
// Prints all values of the Strmap in format `key -> value`

void strmap_free(Strmap *tree);
// Frees up memory allocated to the Strmap