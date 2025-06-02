#include <stdio.h>

#define make_empty_strmap() NULL

typedef struct {
    char *key;
    int val;
    strmap left, right;
} strmap;

