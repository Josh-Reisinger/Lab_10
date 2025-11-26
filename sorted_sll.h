#ifndef SORTED_SLL_H
#define SORTED_SLL_H

typedef struct SortedSLLNode {
    char word[100];
    struct SortedSLLNode *next;
} SortedSLLNode;

void insert_sorted_sll(SortedSLLNode **head, const char *word);

#endif // SORTED_SLL_H
