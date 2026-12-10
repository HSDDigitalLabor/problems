#include <stdbool.h>
#include <stdlib.h>

#ifndef BINARY_TREE_TYPES_DEFINED
#define BINARY_TREE_TYPES_DEFINED

typedef struct Node {
  int value;
  struct Node *left;
  struct Node *right;
} Node;

Node *newNode(int value, Node *left, Node *right);
Node *insert(int value, Node *tree);
bool exists(int value, Node *tree);
void freeTree(Node *tree);
#endif

Node *newNode(int value, Node *left, Node *right) {}

Node *insert(int value, Node *tree) {}

bool exists(int value, Node *tree) {}

void freeTree(Node *tree) {}

int main(void) {}