#ifndef MAP_H
#define MAP_H

#define make_empty_strmap() NULL

#define NOT_FOUND -1

typedef struct Strmap {
    char *key;
    int val;
    struct Strmap *left;
    struct Strmap *right;
} Strmap;

// Adds a given (key, val) to the given tree.
// usage: strmap_add( tree, key, val )
// pre: key is not NULL
// post: returns a pointer to the tree.
Strmap *strmap_add(Strmap *tree, char *key, int val);


// Creates a new tree from a list of keys and a list of values
// usage: strmap_from_list(keys, vals, n)
// pre: key_list and val_list are the same size
// post: returns a pointer to the tree
Strmap *strmap_from_list(char *keys[], int vals[], int n);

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

#endif
