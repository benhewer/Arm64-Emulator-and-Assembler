#include <stdlib.h>
#include "token.h"
#include "utilities.h"

typedef struct Node {
  Token token;
  struct Node *next;
} Node;

#define create_linked_list() NULL

// Creates a new linked list node containing the given token
static Node *linkedlist_makenode(Token token) {
  Node *newnode = NEW(Node);
  newnode->token = token;
  newnode->next = NULL;

  return newnode;
}

Node *linkedlist_add(Node *node, Token new) {
  if (node == NULL) {
    return linkedlist_makenode(new);
  } else {
    Node *end = node;

    while (end->next != NULL) {
      end = end->next;
    }

    end->next = linkedlist_makenode(new);
    return node;
  }
}

Token linkedlist_get(Node *node, int index) {
  Node *cur = node;

  for (int i = 0; i < index; i++) {
    cur = cur->next;
  }

  return cur->token;
}

Node *linkedlist_advance(Node *node) {
  return node->next;
}

size_t linkedlist_len(Node *node) {
  size_t len = 0;

  while (node != NULL) {
    len++;
    node = node->next;
  }

  return len;
}

// Frees any dynamically allocated memory within a Token, based on its type
static void token_free(Token token) {
  switch (token.type) {
    case token_is_reg:
      free(token.value.reg);
      break;
    case token_is_directive:
      free(token.value.directive);
      break;
    case token_is_label:
      free(token.value.label);
      break;
    default:
      break;
  }
}

void linkedlist_free(Node *node) {
  Node *cur = node;
  Node *next;

  while (cur != NULL) {
    next = cur->next;
    token_free(cur->token);
    free(cur);
    cur = next;
  }
}
