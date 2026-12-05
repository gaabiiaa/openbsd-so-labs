/* Lab 11 - Ex 2: M cititori si K scriitori protejati cu pthread_rwlock_t
 * Compilare: cc -Wall -Wextra -pthread rwlock_basic.c -o rwlock_basic
 * Rulare:    ./rwlock_basic
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

#define M_READERS 10
#define K_WRITERS 5

int a = 0;
pthread_rwlock_t rw;

void *reader(void *arg) {
    int id = *(int *)arg;
    free(arg);

    pthread_rwlock_rdlock(&rw);
    printf("[Reader %2d] read a = %d\n", id, a);
    usleep(20000); /* 20 ms pentru a observa concurenta */
    pthread_rwlock_unlock(&rw);
    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;
    free(arg);

    pthread_rwlock_wrlock(&rw);
    a = id;
    printf("[Writer %2d] wrote a = %d\n", id, a);
    usleep(30000); /* 30 ms */
    pthread_rwlock_unlock(&rw);
    return NULL;
}

typedef struct {
    int is_writer;
    int id;
} Task;

int main(void) {
    srand((unsigned int)time(NULL));

    if (pthread_rwlock_init(&rw, NULL)) {
        perror("pthread_rwlock_init");
        return errno;
    }

    int total = M_READERS + K_WRITERS;
    Task tasks[M_READERS + K_WRITERS];
    pthread_t threads[M_READERS + K_WRITERS];

    int idx = 0;
    for (int i = 1; i <= M_READERS; i++) {
        tasks[idx].is_writer = 0;
        tasks[idx].id = i;
        idx++;
    }
    for (int i = 1; i <= K_WRITERS; i++) {
        tasks[idx].is_writer = 1;
        tasks[idx].id = i;
        idx++;
    }

    /* Amestecare Fisher-Yates pentru lansare in ordine aleatoare */
    for (int i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Task tmp = tasks[i];
        tasks[i] = tasks[j];
        tasks[j] = tmp;
    }

    for (int i = 0; i < total; i++) {
        int *id = malloc(sizeof(int));
        if (!id) {
            perror("malloc");
            return errno;
        }
        *id = tasks[i].id;

        if (tasks[i].is_writer) {
            if (pthread_create(&threads[i], NULL, writer, id)) {
                perror("pthread_create writer");
                free(id);
                return errno;
            }
        } else {
            if (pthread_create(&threads[i], NULL, reader, id)) {
                perror("pthread_create reader");
                free(id);
                return errno;
            }
        }

        /* Distanta aleatoare de cateva milisecunde (1 - 15 ms) */
        usleep((useconds_t)((1 + rand() % 15) * 1000));
    }

    for (int i = 0; i < total; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_rwlock_destroy(&rw);
    return 0;
}
