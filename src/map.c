#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "map.h"
#include "utilities.h"

// creates a new Strmap node, initialising left and right to be null
// allocates heap memory
// usage: strmap_makenode( key, val )
// pre: key is not NULL
static Strmap *strmap_makenode(char *key, int val) {
    Strmap *newnode = NEW( Strmap );
    assert(key != NULL);
    key = strdup(key);
    newnode->key = key;
    newnode->val = val;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

Strmap *strmap_add(Strmap *tree, char *key, int val) {
   if (tree == NULL) {
       return strmap_makenode(key, val);
   }
   
   int cmp = strcmp(key, tree->key);
   if (cmp == 0) {
       tree->val = val;
   } else if ( cmp < 0 ) {
       tree->left = strmap_add(tree->left, key, val); 
   } else {
       tree->right = strmap_add(tree->right, key, val);
   }
   return tree;
}

Strmap *strmap_from_list(char *keys[], int vals[], int n) {
    Strmap *map = make_empty_strmap();

    for (int i = 0; i < n; i++) {
        map = strmap_add(map, keys[i], vals[i]);
    }

    return map;
}

int strmap_get(Strmap *tree, char *key) {
   assert(key != NULL);
   if (tree == NULL) {
       return NOT_FOUND;
   }
   int cmp = strcmp(key, tree->key);
   if (cmp == 0) {
       return tree->val;
   } else if (cmp < 0) {
       return strmap_get(tree->left, key);
   } else {
       return strmap_get(tree->right, key);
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
    if (tree == NULL) return;

    if (tree->left != NULL) strmap_free(tree->left);
    if (tree->right != NULL) strmap_free(tree->right);
    free(tree->key);
    free(tree);
}
