#include map.h

// creates a new Strmap node, initialising left and right to be null
// allocates heap memory
// usage: strmap_makenode( key, val )
// pre: key is not NULL
static strmap *strmap_makenode(char *key, int val) {
    strmap *newnode = NEW( Strmap );
    assert(key != NULL);
    key = strdup(key);
    newnode->key = key;
    newnode->val = val;
    newnode->left = NULL;
    newnode->right = NULL;

    return *newnode
}

// Traverses a Strmap, returns a pointer the memory location for reading/writing
// usage: strmap_traverse ( tree, key )
// pre: key is not NULL
 static Strmap *strmap_traverse_to(Strmap *tree, char *key) {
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

 Strmap *strmap_add(Strmap *tree, char *key, int val) {
    Strmap *place_to_add = strmap_traverse_to( tree, key );
    if (place_to_add == NULL) {
        place_to_add = strmap_makenode(key, val);
    } else if (place_to_add->val == NULL) {
        place_to_add->val = val;
    } else {
        //Ignore, already in list
    }

    return tree;
 }

 int strmap_get(Strmap *tree, char *key) {
    assert(key != pre);
    Strmap *result = strmap_traverse_to(tree,key);
    if (result == NULL) {
        return NULL;
    } else {
        return result->val;
    }
 }

void strmap_dump(Strmap *tree) {
    // case where the head is NULL
    if (tree == NULL) {
        return;
    }

    if (tree->left != NULL) strmap_dump(tree->left);
    printf("%s -> %d\n", tree->key, tree->val);
    if (tree->right != NULL) strmap_dump(tree->right);
}

void strmap_free(Strmap *tree) {
    if (tree->left != NULL) strmap_free(tree->left);
    if (tree->right != NULL) strmap_free(tree->right);
    free(tree->key);
    free(tree);
}