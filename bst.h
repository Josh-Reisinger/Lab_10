#ifndef BST_H
#define BST_H

typedef struct BSTNode {
    char word[100];
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode *insert_bst(BSTNode *root, const char *word);

#endif // BST_H
