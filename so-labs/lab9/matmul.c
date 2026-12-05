/* Lab 9 - Ex 2: Produsul a doua matrice (un thread per element rezultat)
 * Compilare: cc -Wall -Wextra -pthread matmul.c -o matmul
 * Rulare:    ./matmul
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

#define M 3
#define P 2
#define N 3

int A[M][P] = {
    {1, 2},
    {3, 4},
    {5, 6}
};

int B[P][N] = {
    {7, 8, 9},
    {10, 11, 12}
};

int C[M][N];

typedef struct {
    int row;
    int col;
} Cell;

void *compute_cell(void *arg) {
    Cell *cell = (Cell *)arg;
    int r = cell->row;
    int c = cell->col;
    free(cell);

    int sum = 0;
    for (int k = 0; k < P; k++) {
        sum += A[r][k] * B[k][c];
    }
    C[r][c] = sum;
    return NULL;
}

int main(void) {
    pthread_t threads[M][N];

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            Cell *cell = malloc(sizeof(Cell));
            if (!cell) {
                perror("malloc");
                return errno;
            }
            cell->row = i;
            cell->col = j;
            if (pthread_create(&threads[i][j], NULL, compute_cell, cell)) {
                perror("pthread_create");
                free(cell);
                return errno;
            }
        }
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (pthread_join(threads[i][j], NULL)) {
                perror("pthread_join");
                return errno;
            }
        }
    }

    printf("Matricea C = A * B (%dx%d):\n", M, N);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%4d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}
