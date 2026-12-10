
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

enum TestResult { TEST_PASS = 0, TEST_FAIL = 1 };

// helpers: annotated with test_ to avoid name conflicts
// with function students defined

Node *test_newNode(int value, Node *left, Node *right) {
  Node *n = malloc(sizeof(Node));
  if (n == NULL) {
    return NULL;
  }

  n->value = value;
  n->left = left;
  n->right = right;

  return n;
}

void test_freeTree(Node *root) {
  if (root == NULL) {
    return;
  }

  test_freeTree(root->left);
  test_freeTree(root->right);
  free(root);
}

/* Returns 1 if two trees have identical shape and values. */
int test_treesEqual(const Node *a, const Node *b) {
  if (a == NULL || b == NULL) {
    return a == b;
  }

  return a->value == b->value && test_treesEqual(a->left, b->left) &&
         test_treesEqual(a->right, b->right);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    return TEST_FAIL;
  }

  int test_case = atoi(argv[1]);

  switch (test_case) {

  // 0: Empty tree
  case 0: {
    return exists(5, NULL) == false ? TEST_PASS : TEST_FAIL;
  }

  // 1: Insert into an empty tree
  case 1: {
    Node *tree = insert(5, NULL);

    int ok = tree != NULL && tree->value == 5 && tree->left == NULL &&
             tree->right == NULL;

    test_freeTree(tree);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 2: Insert values into a tree with two levels
  case 2: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);

    Node *expected = test_newNode(5, test_newNode(3, NULL, NULL),
                                  test_newNode(8, NULL, NULL));

    int ok = test_treesEqual(tree, expected);

    test_freeTree(tree);
    test_freeTree(expected);

    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 3: Insert values into a larger tree
  case 3: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);
    tree = insert(2, tree);
    tree = insert(4, tree);
    tree = insert(7, tree);
    tree = insert(9, tree);

    Node *expected = test_newNode(5,
                                  test_newNode(3, test_newNode(2, NULL, NULL),
                                               test_newNode(4, NULL, NULL)),
                                  test_newNode(8, test_newNode(7, NULL, NULL),
                                               test_newNode(9, NULL, NULL)));

    int ok = test_treesEqual(tree, expected);

    test_freeTree(tree);
    test_freeTree(expected);

    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 4: Duplicate values are inserted into the right subtree
  case 4: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(5, tree);
    tree = insert(5, tree);

    Node *expected = test_newNode(
        5, NULL, test_newNode(5, NULL, test_newNode(5, NULL, NULL)));

    int ok = test_treesEqual(tree, expected);

    test_freeTree(tree);
    test_freeTree(expected);

    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 5: Insert values in ascending order
  case 5: {
    Node *tree = NULL;

    tree = insert(1, tree);
    tree = insert(2, tree);
    tree = insert(3, tree);
    tree = insert(4, tree);

    Node *expected = test_newNode(
        1, NULL,
        test_newNode(2, NULL,
                     test_newNode(3, NULL, test_newNode(4, NULL, NULL))));

    int ok = test_treesEqual(tree, expected);

    test_freeTree(tree);
    test_freeTree(expected);

    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 6: Insert values in descending order
  case 6: {
    Node *tree = NULL;

    tree = insert(4, tree);
    tree = insert(3, tree);
    tree = insert(2, tree);
    tree = insert(1, tree);

    Node *expected = test_newNode(
        4,
        test_newNode(3, test_newNode(2, test_newNode(1, NULL, NULL), NULL),
                     NULL),
        NULL);

    int ok = test_treesEqual(tree, expected);

    test_freeTree(tree);
    test_freeTree(expected);

    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 7: Search for the root
  case 7: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);

    int ok = exists(5, tree);

    test_freeTree(tree);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 8: Search for values in the left and right subtrees
  case 8: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);
    tree = insert(2, tree);
    tree = insert(4, tree);
    tree = insert(7, tree);
    tree = insert(9, tree);

    int ok = exists(2, tree) && exists(3, tree) && exists(4, tree) &&
             exists(7, tree) && exists(8, tree) && exists(9, tree);

    test_freeTree(tree);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 9: Search for values that do not exist
  case 9: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);

    int ok = !exists(1, tree) && !exists(4, tree) && !exists(6, tree) &&
             !exists(10, tree);

    test_freeTree(tree);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 10: Search in an empty tree
  case 10: {
    return !exists(0, NULL) ? TEST_PASS : TEST_FAIL;
  }

  // 11: Search for duplicate values
  case 11: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(5, tree);
    tree = insert(5, tree);

    int ok = exists(5, tree);

    test_freeTree(tree);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 12: Free an empty tree
  case 12: {
    freeTree(NULL);
    return TEST_PASS;
  }

  // 13: Free a single-node tree
  case 13: {
    Node *tree = insert(5, NULL);

    if (tree == NULL) {
      return TEST_FAIL;
    }

    freeTree(tree);
    return TEST_PASS;
  }

  // 14: Free a larger tree
  case 14: {
    Node *tree = NULL;

    tree = insert(5, tree);
    tree = insert(3, tree);
    tree = insert(8, tree);
    tree = insert(2, tree);
    tree = insert(4, tree);
    tree = insert(7, tree);
    tree = insert(9, tree);

    if (tree == NULL) {
      return TEST_FAIL;
    }

    freeTree(tree);
    return TEST_PASS;
  }

  default:
    return TEST_FAIL;
  }
}
