#ifndef SLL_H
#define SLL_H

typedef struct SLLNode {
    char word[100];
    struct SLLNode *next;
} SLLNode;

void insert_sll(SLLNode **head, const char *word);

#endif // SLL_H
