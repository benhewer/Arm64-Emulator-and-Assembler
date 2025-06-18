#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "token.h"
#include "utilities.h"

typedef struct Node {
    Token token;
    struct Node *next;
} Node;

#define create_linked_list() NULL

// Adds a new token to the end of the linked list, returning a pointer to the
// start of the modified linked list
Node *linkedlist_add(Node *node, Token new);

// Returns the token at the specified index in the linked list
Token linkedlist_get(Node *node, int index);

// Returns the next node in the linked list
Node *linkedlist_advance(Node *node);

// Returns the number of nodes in the linked list
size_t linkedlist_len(Node *node);

// Frees all nodes in the linked list
void linkedlist_free(Node *node);

#endif
