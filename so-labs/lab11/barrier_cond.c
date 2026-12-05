/* Lab 11 - Ex 1: Reimplementarea barierei cu variabila conditie
 * Compilare: cc -Wall -Wextra -pthread barrier_cond.c -o barrier_cond
 * Rulare:    ./barrier_cond
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

#define NTHRS 5

pthread_mutex_t mtx;
pthread_cond_t cond;
int arrived = 0;
int total_threads = 0;
int generation = 0;

int init(int n) {
    total_threads = n;
    arrived = 0;
    generation = 0;

    if (pthread_mutex_init(&mtx, NULL)) {
        perror("pthread_mutex_init");
        return errno;
    }
    if (pthread_cond_init(&cond, NULL)) {
        perror("pthread_cond_init");
        return errno;
    }
    return 0;
}

int barrier_point(void) {
    pthread_mutex_lock(&mtx);
    int gen = generation;
    arrived++;

    if (arrived == total_threads) {
        arrived = 0;
        generation++;
        pthread_cond_broadcast(&cond);
    } else {
        while (gen == generation) {
            pthread_cond_wait(&cond, &mtx);
        }
    }

    pthread_mutex_unlock(&mtx);
    return 0;
}

void *tfun(void *v) {
    int *tid = (int *)v;

    printf("%d reached the barrier\n", *tid);
    barrier_point();
    printf("%d passed the barrier\n", *tid);

    free(tid);
    return NULL;
}

int main(void) {
    printf("NTHRS=%d\n", NTHRS);

    if (init(NTHRS)) {
        return errno;
    }

    pthread_t threads[NTHRS];

    for (int i = 0; i < NTHRS; i++) {
        int *tid = malloc(sizeof(int));
        if (!tid) {
            perror("malloc");
            return errno;
        }
        *tid = i;
        if (pthread_create(&threads[i], NULL, tfun, tid)) {
            perror("pthread_create");
            free(tid);
            return errno;
        }
    }

    for (int i = 0; i < NTHRS; i++) {
        if (pthread_join(threads[i], NULL)) {
            perror("pthread_join");
            return errno;
        }
    }

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);
    return 0;
}
