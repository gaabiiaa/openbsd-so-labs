/* Lab 10 - Ex 1: Gestionarea resurselor cu mutex
 * Compilare: cc -Wall -Wextra -pthread count.c -o count
 * Rulare:    ./count
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

#define MAX_RESOURCES 5
#define NUM_THREADS 5

int available_resources = MAX_RESOURCES;
pthread_mutex_t mtx;

int decrease_count(int count) {
    pthread_mutex_lock(&mtx);
    if (available_resources < count) {
        pthread_mutex_unlock(&mtx);
        return -1;
    }
    available_resources -= count;
    printf("Got %d resources %d remaining\n", count, available_resources);
    pthread_mutex_unlock(&mtx);
    return 0;
}

int increase_count(int count) {
    pthread_mutex_lock(&mtx);
    available_resources += count;
    printf("Released %d resources %d remaining\n", count, available_resources);
    pthread_mutex_unlock(&mtx);
    return 0;
}

void *worker(void *arg) {
    int count = *(int *)arg;
    free(arg);

    while (decrease_count(count) == -1) {
        usleep(1000);
    }

    usleep(10000);
    increase_count(count);
    return NULL;
}

int main(void) {
    printf("MAX_RESOURCES=%d\n", MAX_RESOURCES);

    if (pthread_mutex_init(&mtx, NULL)) {
        perror("pthread_mutex_init");
        return errno;
    }

    pthread_t threads[NUM_THREADS];
    int requests[NUM_THREADS] = {2, 2, 1, 3, 2};

    for (int i = 0; i < NUM_THREADS; i++) {
        int *arg = malloc(sizeof(int));
        if (!arg) {
            perror("malloc");
            return errno;
        }
        *arg = requests[i];
        if (pthread_create(&threads[i], NULL, worker, arg)) {
            perror("pthread_create");
            free(arg);
            return errno;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            perror("pthread_join");
            return errno;
        }
    }

    pthread_mutex_destroy(&mtx);
    return 0;
}
