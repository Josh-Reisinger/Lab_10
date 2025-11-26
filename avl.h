#ifndef AVL_H
#define AVL_H

typedef struct AVLNode {
    char word[100];
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

AVLNode *insert_avl(AVLNode *node, const char *word);

#endif // AVL_H
