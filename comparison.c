#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#include "sll.h"
#include "sorted_sll.h"
#include "bst.h"
#include "avl.h"

#define MAX_WORDS 25000

void measure_insertion_time(const char *filename) {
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
    fclose(file);

    // Re-open file for Sorted Linked List
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0; // Reset word counter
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
    fclose(file);

    // Re-open file for Balanced Bonaru Tree
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0; // Reset word counter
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
    fclose(file);

    // Re-open file for AVL Tree
    file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    word_count = 0; // Reset word counter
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
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> <file3>\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        printf("\nProcessing file: %s for %d words\n", argv[i], MAX_WORDS);
        measure_insertion_time(argv[i]);
    }

    return 0;
}
