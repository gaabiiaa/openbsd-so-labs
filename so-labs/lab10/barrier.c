/* Lab 10 - Ex 2: Bariera cu mutex si semafor
 * Compilare: cc -Wall -Wextra -pthread barrier.c -o barrier
 * Rulare:    ./barrier
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <errno.h>

#define NTHRS 5

pthread_mutex_t mtx;
sem_t sem;
int arrived = 0;
int total_threads = 0;

int init(int n) {
    total_threads = n;
    arrived = 0;

    if (pthread_mutex_init(&mtx, NULL)) {
        perror("pthread_mutex_init");
        return errno;
    }
    if (sem_init(&sem, 0, 0)) {
        perror("sem_init");
        return errno;
    }
    return 0;
}

int barrier_point(void) {
    pthread_mutex_lock(&mtx);
    arrived++;
    if (arrived == total_threads) {
        for (int i = 0; i < total_threads - 1; i++) {
            if (sem_post(&sem)) {
                perror("sem_post");
                pthread_mutex_unlock(&mtx);
                return errno;
            }
        }
        pthread_mutex_unlock(&mtx);
        return 0;
    }
    pthread_mutex_unlock(&mtx);

    if (sem_wait(&sem)) {
        perror("sem_wait");
        return errno;
    }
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
    sem_destroy(&sem);
    return 0;
}
