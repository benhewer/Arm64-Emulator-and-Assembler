#include <stdio.h>

#define make_empty_strmap() NULL

typedef struct {
    char *key;
    int val;
    strmap *left, *right;
} strmap;


static strmap strmap_makenode(char *key, int val);
// Creates a new strmap node, initialising left and right to be null
// allocates heap memory

static strmap *strmap_traverse(strmap *tree, char *key);
// traverses a strmap, returns a pointer the memory location for reading/writing

strmap *strmap_add(strmap *tree, char *key, int val);
// Adds a given (key, val) to the given tree.
// if already present, ignore new value.

int strmap_get(strmap *tree, char *key);
// Returns the value associated with a key.
// Returns NULL if the key is not in the tree .

void strmap_dump(strmap *tree);
// Prints all values of the strmap in format `key -> value`