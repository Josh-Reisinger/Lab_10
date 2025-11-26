#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sll.h"

SLLNode *create_node(const char *word) {
    SLLNode *new_node = (SLLNode *)malloc(sizeof(SLLNode));
    strcpy(new_node->word, word);
    new_node->next = NULL;
    return new_node;
}

void insert_sll(SLLNode **head, const char *word) {
    SLLNode *new_node = create_node(word);
    new_node->next = *head;
    *head = new_node;
}
