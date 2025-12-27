#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 100000000  // 100 MB

int count_words(const char *text) {
    int count = 0, in_word = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (isspace(text[i])) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
    }
    return count;
}

int main() {
    char *text = (char *)malloc(MAX_SIZE);
    if (!text) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    FILE *file = fopen("100MB-TXT-FILE.txt", "r");
    if (!file) {
        printf("Error opening file.\n");
        free(text);
        return 1;
    }

    size_t bytes_read = fread(text, 1, MAX_SIZE - 1, file);
    text[bytes_read] = '\0';
    fclose(file);

    clock_t start = clock();
    int total_words = count_words(text);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\n-----------------------------------------------------------------------\n");
    printf("| Executed By : Hazami (215664) , Aliss (214007) , Mirsyalni (215569) |\n");
    printf("-----------------------------------------------------------------------\n");
    printf("| Number of Processors : 1                                            |\n");
    printf("-----------------------------------------------------------------------\n");
    printf("| Sequential Processing                                               |\n");
    printf("-----------------------------------------------------------------------\n");
    printf("| %-30s | %-34s |\n", "Word Count", "Execution Time (s)");
    printf("-----------------------------------------------------------------------\n");
    printf("| %-30d | %-34.6f |\n", total_words, time_taken);
    printf("-----------------------------------------------------------------------\n");

    free(text);
    return 0;
}
