#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(AVLNode *node) {
    if (node == NULL)
        return 0;
    return node->height;
}

AVLNode *create_avl_node(const char *word) {
    AVLNode *new_node = (AVLNode *)malloc(sizeof(AVLNode));
    strcpy(new_node->word, word);
    new_node->left = new_node->right = NULL;
    new_node->height = 1;  // New node is initially added at leaf
    return new_node;
}

AVLNode *right_rotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    // Return new root
    return x;
}

AVLNode *left_rotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    // Return new root
    return y;
}

int get_balance(AVLNode *node) {
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

AVLNode *insert_avl(AVLNode *node, const char *word) {
    // Perform normal BST insertion
    if (node == NULL)
        return create_avl_node(word);

    if (strcmp(word, node->word) < 0)
        node->left = insert_avl(node->left, word);
    else if (strcmp(word, node->word) >= 0)
        node->right = insert_avl(node->right, word);
    else
        return node;  // Duplicate keys are not allowed

    // Update height of this ancestor node
    node->height = 1 + max(height(node->left), height(node->right));

    // Get the balance factor of this ancestor node to check whether
    // this node became unbalanced
    int balance = get_balance(node);

    // Left Left Case
    if (balance > 1 && strcmp(word, node->left->word) < 0)
        return right_rotate(node);

    // Right Right Case
    if (balance < -1 && strcmp(word, node->right->word) > 0)
        return left_rotate(node);

    // Left Right Case
    if (balance > 1 && strcmp(word, node->left->word) > 0) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    // Right Left Case
    if (balance < -1 && strcmp(word, node->right->word) < 0) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    // Return the unchanged node pointer
    return node;
}
