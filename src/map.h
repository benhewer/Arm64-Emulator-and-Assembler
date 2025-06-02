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

// Adds a given (key, val) to the given tree.
// if already present, ignore new value.
// usage: strmap_add( tree, key, val )
// pre: key is not NULL
// post: returns a pointer to the tree.
Strmap *strmap_add(Strmap *tree, char *key, int val);

// Returns the value associated with a key.
// Returns NULL if the key is not in the tree.
// usage: strmap_get( tree, key )
// pre key is not NULL
int strmap_get(Strmap *tree, char *key);

// Prints all values of the Strmap in format `key -> value`
// in-order
// usage: strmap_dump( tree )
void strmap_dump(Strmap *tree);

// Frees up memory allocated to the Strmap
// usage: strmap_free( tree )
void strmap_free(Strmap *tree);
