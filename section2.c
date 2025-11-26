#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

#include "sll.h"
#include "sorted_sll.h"
#include "bst.h"
#include "avl.h"

#define MAX_WORDS 25000
#define NUM_SEARCHES 100

// Search function for Single Linked List
int search_sll(SLLNode *head, const char *word) {
    SLLNode *current = head;
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return 1; // Found
        }
        current = current->next;
    }
    return 0; // Not found
}

// Search function for Sorted Linked List
int search_sorted_sll(SortedSLLNode *head, const char *word) {
    SortedSLLNode *current = head;
    while (current != NULL) {
        int cmp = strcmp(current->word, word);
        if (cmp == 0) {
            return 1; // Found
        }
        if (cmp > 0) {
            return 0; // Word would be before current, so not in list
        }
        current = current->next;
    }
    return 0; // Not found
}

// Search function for BST (depth-first)
int search_bst(BSTNode *root, const char *word) {
    if (root == NULL) {
        return 0; // Not found
    }
    int cmp = strcmp(word, root->word);
    if (cmp == 0) {
        return 1; // Found
    } else if (cmp < 0) {
        return search_bst(root->left, word);
    } else {
        return search_bst(root->right, word);
    }
}

// Search function for AVL Tree (uses BST search)
int search_avl(AVLNode *root, const char *word) {
    if (root == NULL) {
        return 0; // Not found
    }
    int cmp = strcmp(word, root->word);
    if (cmp == 0) {
        return 1; // Found
    } else if (cmp < 0) {
        return search_avl(root->left, word);
    } else {
        return search_avl(root->right, word);
    }
}

void measure_insertion_time(const char *filename, char **search_words, int *num_search_words) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char word[100];
    int word_count = 0;

#ifdef _WIN32
    LARGE_INTEGER frequency;
    LARGE_INTEGER start, end;
    double interval;
    QueryPerformanceFrequency(&frequency);
#else
    struct timespec start, end;
    double interval;
#endif

    // Measure Single Linked List insertion
    SLLNode *sll_head = NULL;
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    while (fscanf(file, "%s", word) != EOF && word_count < MAX_WORDS) {
        insert_sll(&sll_head, word);
        
        // Store random words for searching
        if (*num_search_words < NUM_SEARCHES && rand() % 100 == 0) {
            search_words[*num_search_words] = malloc(strlen(word) + 1);
            strcpy(search_words[*num_search_words], word);
            (*num_search_words)++;
        }
        
        word_count++;
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Insertion time for Single Linked List (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Insertion time for Single Linked List (Linux) = %f seconds\n", interval);
#endif

    // Measure search time for Single Linked List
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    for (int i = 0; i < *num_search_words; i++) {
        search_sll(sll_head, search_words[i]);
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Search time for Single Linked List (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Search time for Single Linked List (Linux) = %f seconds\n", interval);
#endif

    fclose(file);

    // Re-open file for Sorted Linked List
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0;
    SortedSLLNode *sorted_sll_head = NULL;
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    while (fscanf(file, "%s", word) != EOF && word_count < MAX_WORDS) {
        insert_sorted_sll(&sorted_sll_head, word);
        word_count++;
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Insertion time for Sorted Linked List (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Insertion time for Sorted Linked List (Linux) = %f seconds\n", interval);
#endif

    // Measure search time for Sorted Linked List
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    for (int i = 0; i < *num_search_words; i++) {
        search_sorted_sll(sorted_sll_head, search_words[i]);
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Search time for Sorted Linked List (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Search time for Sorted Linked List (Linux) = %f seconds\n", interval);
#endif

    fclose(file);

    // Re-open file for BST
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0;
    BSTNode *bst_root = NULL;
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    while (fscanf(file, "%s", word) != EOF && word_count < MAX_WORDS) {
        bst_root = insert_bst(bst_root, word);
        word_count++;
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Insertion time for Balanced Binary Tree (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Insertion time for Balanced Binary Tree (Linux) = %f seconds\n", interval);
#endif

    // Measure search time for BST
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    for (int i = 0; i < *num_search_words; i++) {
        search_bst(bst_root, search_words[i]);
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Search time for Balanced Binary Tree (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Search time for Balanced Binary Tree (Linux) = %f seconds\n", interval);
#endif

    fclose(file);

    // Re-open file for AVL Tree
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0;
    AVLNode *avl_root = NULL;
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    while (fscanf(file, "%s", word) != EOF && word_count < MAX_WORDS) {
        avl_root = insert_avl(avl_root, word);
        word_count++;
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Insertion time for AVL Tree (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Insertion time for AVL Tree (Linux) = %f seconds\n", interval);
#endif

    // Measure search time for AVL Tree
#ifdef _WIN32
    QueryPerformanceCounter(&start);
#else
    clock_gettime(CLOCK_REALTIME, &start);
#endif

    for (int i = 0; i < *num_search_words; i++) {
        search_avl(avl_root, search_words[i]);
    }

#ifdef _WIN32
    QueryPerformanceCounter(&end);
    interval = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    printf("Search time for AVL Tree (Windows) = %f seconds\n", interval);
#else
    clock_gettime(CLOCK_REALTIME, &end);
    interval = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Search time for AVL Tree (Linux) = %f seconds\n", interval);
#endif

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));
    char *search_words[NUM_SEARCHES];
    int num_search_words = 0;

    for (int i = 1; i < argc; i++) {
        printf("\nProcessing file: %s for %d words\n", argv[i], MAX_WORDS);
        measure_insertion_time(argv[i], search_words, &num_search_words);
        printf("Number of search words collected: %d\n", num_search_words);
    }

    // Free allocated memory
    for (int i = 0; i < num_search_words; i++) {
        free(search_words[i]);
    }

    return 0;
}
