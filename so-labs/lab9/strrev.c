/* Lab 9 - Ex 1: Inversarea unui sir de caractere intr-un thread separat
 * Compilare: cc -Wall -Wextra -pthread strrev.c -o strrev
 * Rulare:    ./strrev hello
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>

void *reverse_string(void *arg) {
    const char *src = (const char *)arg;
    size_t len = strlen(src);

    char *rev = malloc(len + 1);
    if (!rev) {
        perror("malloc");
        return NULL;
    }

    for (size_t i = 0; i < len; i++) {
        rev[i] = src[len - 1 - i];
    }
    rev[len] = '\0';

    return rev;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <string>\n", argv[0]);
        return 1;
    }

    pthread_t thr;
    if (pthread_create(&thr, NULL, reverse_string, argv[1])) {
        perror("pthread_create");
        return errno;
    }

    void *result = NULL;
    if (pthread_join(thr, &result)) {
        perror("pthread_join");
        return errno;
    }

    if (result) {
        printf("%s\n", (char *)result);
        free(result);
    }

    return 0;
}
