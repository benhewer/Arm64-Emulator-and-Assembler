#include map.h

// creates a new Strmap node, initialising left and right to be null
// allocates heap memory
// usage: strmap_makenode( key, val )
// pre: key is not NULL
static strmap *strmap_makenode(char *key, int val) {
    assert(key != NULL);
    key = strdup(key);
    strmap *newnode = strmap {
        key,
        val,
        left = NULL,
        right = NULL
    };

    return *newnode
}

// Traverses a Strmap, returns a pointer the memory location for reading/writing
// usage: strmap_traverse ( tree, key )
// pre: key is not NULL
 static Strmap *strmap_traverse(Strmap *tree, char *key) {
    assert( key != NULL );

    if (tree == NULL) {
        return tree;
    }

    int cmp = strcmp(key, tree->key);
    
    if (cmp == 0) {
        // found `key` at `tree`
        return tree;
    } else if (cmp < 0) {
        // `key` is left
        return t->left;
    } else {
        // `key` is right
        return t->right;
    }
 }