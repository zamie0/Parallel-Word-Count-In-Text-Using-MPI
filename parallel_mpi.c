#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mpi.h>

#define MAX_SIZE 100000000  // 100 MB

// Word count function
int count_words(const char *text, int length) {
    int count = 0, in_word = 0;
    for (int i = 0; i < length; i++) {
        if (isspace(text[i])) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
    }
    return count;
}

int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char *full_text = NULL;
    int text_len = 0;
    int *sendcounts = NULL, *displs = NULL;

    if (rank == 0) {
        FILE *file = fopen("100MB-TXT-FILE.txt", "r");
        if (!file) {
            printf("Error opening file.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        full_text = (char *)malloc(MAX_SIZE * sizeof(char));
        if (!full_text) {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        size_t bytes_read = fread(full_text, sizeof(char), MAX_SIZE - 1, file);
        full_text[bytes_read] = '\0';
        text_len = (int)bytes_read;
        fclose(file);

        sendcounts = (int *)malloc(size * sizeof(int));
        displs = (int *)malloc(size * sizeof(int));

        int base_chunk = text_len / size;
        int start = 0;

        for (int i = 0; i < size; i++) {
            int chunk_start = start;
            int chunk_end = (i == size - 1) ? text_len : chunk_start + base_chunk;

            // Avoid cutting words
            if (i != size - 1) {
                while (chunk_end < text_len && !isspace(full_text[chunk_end])) {
                    chunk_end++;
                }
            }

            displs[i] = chunk_start;
            sendcounts[i] = chunk_end - chunk_start;
            start = chunk_end;
        }
    }

    // Send chunk lengths to all processes
    int local_len;
    MPI_Scatter(sendcounts, 1, MPI_INT, &local_len, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Allocate memory for each process's chunk
    char *local_text = (char *)malloc((local_len + 1) * sizeof(char));
    if (!local_text) {
        printf("Rank %d: memory allocation failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Scatter text chunks
    MPI_Scatterv(full_text, sendcounts, displs, MPI_CHAR,
                 local_text, local_len, MPI_CHAR, 0, MPI_COMM_WORLD);

    local_text[local_len] = '\0'; // Null-terminate chunk

    double start_time = MPI_Wtime();

    int local_count = count_words(local_text, local_len);
    int total_count = 0;

    MPI_Reduce(&local_count, &total_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    double end_time = MPI_Wtime();

    if (rank == 0) {
        printf("\n-----------------------------------------------------------------------\n");
        printf("| Executed By : Hazami (215664) , Aliss (214007) , Mirsyalni (215569) |\n");
        printf("-----------------------------------------------------------------------\n");
        printf("| Number of Processors : %d                                            |\n", size);
        printf("-----------------------------------------------------------------------\n");
        printf("| With OpenMPI                                                        |\n");
        printf("-----------------------------------------------------------------------\n");
        printf("| %-30s | %-34s |\n", "Word Count", "Execution Time (s)");
        printf("-----------------------------------------------------------------------\n");
        printf("| %-30d | %-34.6f |\n", total_count, end_time - start_time);
        printf("-----------------------------------------------------------------------\n");
    }

    // Cleanup
    free(local_text);
    if (rank == 0) {
        free(full_text);
        free(sendcounts);
        free(displs);
    }

    MPI_Finalize();
    return 0;
}
