#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sorted_sll.h"

SortedSLLNode *create_sorted_node(const char *word) {
    SortedSLLNode *new_node = (SortedSLLNode *)malloc(sizeof(SortedSLLNode));
    strcpy(new_node->word, word);
    new_node->next = NULL;
    return new_node;
}

void insert_sorted_sll(SortedSLLNode **head, const char *word) {
    SortedSLLNode *new_node = create_sorted_node(word);
    if (*head == NULL || strcmp((*head)->word, word) > 0) {
        new_node->next = *head;
        *head = new_node;
    } else {
        SortedSLLNode *current = *head;
        while (current->next != NULL && strcmp(current->next->word, word) <= 0) {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
}
