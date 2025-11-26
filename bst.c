#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

BSTNode *create_bst_node(const char *word) {
    BSTNode *new_node = (BSTNode *)malloc(sizeof(BSTNode));
    strcpy(new_node->word, word);
    new_node->left = new_node->right = NULL;
    return new_node;
}

BSTNode *insert_bst(BSTNode *root, const char *word) {
    if (root == NULL) {
        return create_bst_node(word);
    }

    if (strcmp(word, root->word) < 0) {
        root->left = insert_bst(root->left, word);
    } else if (strcmp(word, root->word) >= 0) {
        root->right = insert_bst(root->right, word);
    }

    return root;
}
