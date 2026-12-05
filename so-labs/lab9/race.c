/* Lab 9 - Ex 3: Demonstrare race condition pe variabila globala
 * Compilare: cc -Wall -Wextra -pthread race.c -o race
 * Rulare:    ./race
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

#define INCREMENTS 1000000

int a = 0;

void *inc_thread(void *arg) {
    (void)arg;
    for (int i = 0; i < INCREMENTS; i++) {
        a++;
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;

    if (pthread_create(&t1, NULL, inc_thread, NULL)) {
        perror("pthread_create");
        return errno;
    }
    if (pthread_create(&t2, NULL, inc_thread, NULL)) {
        perror("pthread_create");
        return errno;
    }

    if (pthread_join(t1, NULL)) {
        perror("pthread_join");
        return errno;
    }
    if (pthread_join(t2, NULL)) {
        perror("pthread_join");
        return errno;
    }

    printf("Valoarea finala a = %d (asteptat fara race condition: %d)\n",
           a, 2 * INCREMENTS);
    return 0;
}
