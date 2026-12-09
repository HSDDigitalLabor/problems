#include <stdlib.h>

#ifndef BINARY_TREE_TYPES_DEFINED
#define BINARY_TREE_TYPES_DEFINED

typedef struct Node {
  int value;
  struct Node *left;
  struct Node *right;
} Node;

Node *invertTree(Node *root);
#endif

Node *invertTree(Node *root) {}

int main(void) {}