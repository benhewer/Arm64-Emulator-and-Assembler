#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "token.h"
#include "utilities.h"

typedef struct Node {
    Token token;
    struct Node *next;
} Node;

#define create_linked_list() NULL

Node *linkedlist_add(Node *node, Token new);
Token linkedlist_get(Node *node, int index);
Node *linkedlist_advance(Node *node);
size_t linkedlist_len(Node *node);
void linkedlist_free(Node *node);

#endif
