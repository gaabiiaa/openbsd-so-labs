/* Lab 11 - Ex 3: Read-Write lock cu prioritate pentru scriitori (fara starvation)
 * Implementat portabil POSIX (mutex + cond variables), compatibil OpenBSD si Linux.
 * Compilare: cc -Wall -Wextra -pthread rwlock_writer_prio.c -o rwlock_writer_prio
 * Rulare:    ./rwlock_writer_prio
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

#define M_READERS 10
#define K_WRITERS 5

typedef struct {
    pthread_mutex_t mtx;
    pthread_cond_t can_read;
    pthread_cond_t can_write;
    int active_readers;
    int active_writers;
    int waiting_writers;
} wp_rwlock_t;

int wp_rwlock_init(wp_rwlock_t *l) {
    l->active_readers = 0;
    l->active_writers = 0;
    l->waiting_writers = 0;
    if (pthread_mutex_init(&l->mtx, NULL)) return errno;
    if (pthread_cond_init(&l->can_read, NULL)) return errno;
    if (pthread_cond_init(&l->can_write, NULL)) return errno;
    return 0;
}

void wp_rwlock_destroy(wp_rwlock_t *l) {
    pthread_mutex_destroy(&l->mtx);
    pthread_cond_destroy(&l->can_read);
    pthread_cond_destroy(&l->can_write);
}

void wp_rdlock(wp_rwlock_t *l) {
    pthread_mutex_lock(&l->mtx);
    /* Cititorii noi asteapta daca exista un scriitor activ SAU scriitori in asteptare */
    while (l->active_writers > 0 || l->waiting_writers > 0) {
        pthread_cond_wait(&l->can_read, &l->mtx);
    }
    l->active_readers++;
    pthread_mutex_unlock(&l->mtx);
}

void wp_rdunlock(wp_rwlock_t *l) {
    pthread_mutex_lock(&l->mtx);
    l->active_readers--;
    if (l->active_readers == 0 && l->waiting_writers > 0) {
        pthread_cond_signal(&l->can_write);
    }
    pthread_mutex_unlock(&l->mtx);
}

void wp_wrlock(wp_rwlock_t *l) {
    pthread_mutex_lock(&l->mtx);
    l->waiting_writers++;
    while (l->active_writers > 0 || l->active_readers > 0) {
        pthread_cond_wait(&l->can_write, &l->mtx);
    }
    l->waiting_writers--;
    l->active_writers = 1;
    pthread_mutex_unlock(&l->mtx);
}

void wp_wrunlock(wp_rwlock_t *l) {
    pthread_mutex_lock(&l->mtx);
    l->active_writers = 0;
    /* Prioritate pentru scriitori: trezim intai un scriitor daca exista in coada */
    if (l->waiting_writers > 0) {
        pthread_cond_signal(&l->can_write);
    } else {
        pthread_cond_broadcast(&l->can_read);
    }
    pthread_mutex_unlock(&l->mtx);
}

int a = 0;
wp_rwlock_t rw;

void *reader(void *arg) {
    int id = *(int *)arg;
    free(arg);

    wp_rdlock(&rw);
    printf("[Reader %2d] read a = %d\n", id, a);
    usleep(20000);
    wp_rdunlock(&rw);
    return NULL;
}

void *writer(void *arg) {
    int id = *(int *)arg;
    free(arg);

    printf("[Writer %2d] waiting to write...\n", id);
    wp_wrlock(&rw);
    a = id;
    printf("[Writer %2d] wrote a = %d\n", id, a);
    usleep(30000);
    wp_wrunlock(&rw);
    return NULL;
}

typedef struct {
    int is_writer;
    int id;
} Task;

int main(void) {
    srand((unsigned int)time(NULL));

    if (wp_rwlock_init(&rw)) {
        perror("wp_rwlock_init");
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

        usleep((useconds_t)((1 + rand() % 15) * 1000));
    }

    for (int i = 0; i < total; i++) {
        pthread_join(threads[i], NULL);
    }

    wp_rwlock_destroy(&rw);
    return 0;
}
