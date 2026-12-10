#include <stdlib.h>

#ifndef BINARY_TREE_TYPES_DEFINED
#define BINARY_TREE_TYPES_DEFINED

typedef struct Node {
  int value;
  struct Node *left;
  struct Node *right;
} Node;

Node *invertTree(Node *root);
Node *newNode(int value, Node *left, Node *right);
void freeTree(Node *root);
int treesEqual(const Node *a, const Node *b);
#endif

enum TestResult { TEST_PASS = 0, TEST_FAIL = 1 };

/* ---------- helpers ---------- */

Node *newNode(int value, Node *left, Node *right) {
  Node *n = malloc(sizeof(Node));
  if (n == NULL) {
    return NULL;
  }
  n->value = value;
  n->left = left;
  n->right = right;
  return n;
}

void freeTree(Node *root) {
  if (root == NULL) {
    return;
  }
  freeTree(root->left);
  freeTree(root->right);
  free(root);
}

/* Returns 1 if the two trees have identical shape and values. */
int treesEqual(const Node *a, const Node *b) {
  if (a == NULL || b == NULL) {
    return a == b;
  }
  return a->value == b->value && treesEqual(a->left, b->left) &&
         treesEqual(a->right, b->right);
}

/* Builds the perfect tree:
 *         1
 *       /   \
 *      2     3
 *     / \   / \
 *    4   5 6   7
 */
Node *buildPerfectTree(void) {
  return newNode(1, newNode(2, newNode(4, NULL, NULL), newNode(5, NULL, NULL)),
                 newNode(3, newNode(6, NULL, NULL), newNode(7, NULL, NULL)));
}

/* Builds the mirror image of buildPerfectTree(). */
Node *buildMirroredPerfectTree(void) {
  return newNode(1, newNode(3, newNode(7, NULL, NULL), newNode(6, NULL, NULL)),
                 newNode(2, newNode(5, NULL, NULL), newNode(4, NULL, NULL)));
}

/* ---------- tests ---------- */

int main(int argc, char *argv[]) {
  if (argc != 2) {
    return TEST_FAIL;
  }

  int test_case = atoi(argv[1]);

  switch (test_case) {

  // 0: NULL tree returns NULL
  case 0: {
    return (invertTree(NULL) == NULL) ? TEST_PASS : TEST_FAIL;
  }

  // 1: Single node is unchanged
  case 1: {
    Node *root = newNode(1, NULL, NULL);

    if (root == NULL) {
      return TEST_FAIL;
    }

    Node *result = invertTree(root);

    int ok = (result == root && root->value == 1 && root->left == NULL &&
              root->right == NULL);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 2: Root with two children swaps them
  case 2: {
    Node *root = newNode(1, newNode(2, NULL, NULL), newNode(3, NULL, NULL));

    if (root == NULL || root->left == NULL || root->right == NULL) {
      freeTree(root);
      return TEST_FAIL;
    }

    invertTree(root);

    int ok = (root->left->value == 3 && root->right->value == 2 &&
              root->left->left == NULL && root->left->right == NULL &&
              root->right->left == NULL && root->right->right == NULL);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 3: Only a left child moves to the right
  case 3: {
    Node *root = newNode(1, newNode(2, NULL, NULL), NULL);

    if (root == NULL || root->left == NULL) {
      freeTree(root);
      return TEST_FAIL;
    }

    invertTree(root);

    int ok =
        (root->left == NULL && root->right != NULL && root->right->value == 2);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 4: Only a right child moves to the left
  case 4: {
    Node *root = newNode(1, NULL, newNode(2, NULL, NULL));

    if (root == NULL || root->right == NULL) {
      freeTree(root);
      return TEST_FAIL;
    }

    invertTree(root);

    int ok =
        (root->right == NULL && root->left != NULL && root->left->value == 2);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 5: Perfect 3-level tree becomes its mirror image
  case 5: {
    Node *root = buildPerfectTree();
    Node *expected = buildMirroredPerfectTree();

    int ok = 0;
    if (root != NULL && expected != NULL) {
      invertTree(root);
      ok = treesEqual(root, expected);
    }

    freeTree(root);
    freeTree(expected);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 6: Inverting twice restores the original tree
  case 6: {
    Node *root = buildPerfectTree();
    Node *original = buildPerfectTree();

    int ok = 0;
    if (root != NULL && original != NULL) {
      invertTree(root);
      invertTree(root);
      ok = treesEqual(root, original);
    }

    freeTree(root);
    freeTree(original);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 7: Left-skewed chain becomes a right-skewed chain
  case 7: {
    Node *root = newNode(1, newNode(2, newNode(3, NULL, NULL), NULL), NULL);

    if (root == NULL || root->left == NULL || root->left->left == NULL) {
      freeTree(root);
      return TEST_FAIL;
    }

    invertTree(root);

    int ok =
        (root->left == NULL && root->right != NULL && root->right->value == 2 &&
         root->right->left == NULL && root->right->right != NULL &&
         root->right->right->value == 3 && root->right->right->left == NULL &&
         root->right->right->right == NULL);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 8: Returns the same root pointer
  case 8: {
    Node *root = buildPerfectTree();

    if (root == NULL) {
      return TEST_FAIL;
    }

    int ok = (invertTree(root) == root);

    freeTree(root);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  // 9: Asymmetric tree with uneven subtrees
  //        1                 1
  //       / \               / \
  //      2   3     ==>     3   2
  //     /                     / \
  //    4                     .   4   (4 moves to right of 2)
  case 9: {
    Node *root = newNode(1, newNode(2, newNode(4, NULL, NULL), NULL),
                         newNode(3, NULL, NULL));
    Node *expected = newNode(1, newNode(3, NULL, NULL),
                             newNode(2, NULL, newNode(4, NULL, NULL)));

    int ok = 0;
    if (root != NULL && expected != NULL) {
      invertTree(root);
      ok = treesEqual(root, expected);
    }

    freeTree(root);
    freeTree(expected);
    return ok ? TEST_PASS : TEST_FAIL;
  }

  default:
    return TEST_FAIL;
  }
}