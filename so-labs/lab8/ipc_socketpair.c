/* Lab 8 - Ex 1: Comunicare IPC locala bidirectionala cu socketpair(2)
 * Compilare: cc -Wall -Wextra ipc_socketpair.c -o ipc_socketpair
 * Rulare:    ./ipc_socketpair
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <errno.h>

#define BUF_SIZE 1024

static int send_msg(int fd, const char *msg) {
    uint32_t len = (uint32_t)strlen(msg);
    if (write(fd, &len, sizeof(len)) != (ssize_t)sizeof(len)) {
        return -1;
    }
    if (len > 0 && write(fd, msg, len) != (ssize_t)len) {
        return -1;
    }
    return 0;
}

static ssize_t recv_msg(int fd, char *buf, size_t cap) {
    uint32_t len = 0;
    ssize_t n = read(fd, &len, sizeof(len));
    if (n <= 0) {
        return n;
    }
    if (len >= cap) {
        len = (uint32_t)(cap - 1);
    }
    size_t got = 0;
    while (got < len) {
        ssize_t r = read(fd, buf + got, len - got);
        if (r <= 0) {
            return r;
        }
        got += (size_t)r;
    }
    buf[got] = '\0';
    return (ssize_t)got;
}

int main(void) {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) {
        perror("socketpair");
        return errno;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        close(sv[0]);
        close(sv[1]);
        return errno;
    }

    if (pid == 0) {
        /* Proces copil: foloseste sv[1], initiaza comunicarea din mesaj_copil.txt */
        close(sv[0]);

        FILE *f = fopen("mesaj_copil.txt", "r");
        if (!f) {
            perror("fopen mesaj_copil.txt");
            close(sv[1]);
            return errno;
        }

        char line[BUF_SIZE];
        char reply[BUF_SIZE];

        while (fgets(line, sizeof(line), f) != NULL) {
            if (send_msg(sv[1], line) < 0) {
                perror("child send_msg");
                break;
            }
            ssize_t r = recv_msg(sv[1], reply, sizeof(reply));
            if (r <= 0) {
                break;
            }
            printf("[Copil a primit]: %s", reply);
        }

        fclose(f);
        close(sv[1]);
    } else {
        /* Proces parinte: foloseste sv[0], raspunde din mesaj_parinte.txt */
        close(sv[1]);

        FILE *f = fopen("mesaj_parinte.txt", "r");
        if (!f) {
            perror("fopen mesaj_parinte.txt");
            close(sv[0]);
            wait(NULL);
            return errno;
        }

        char incoming[BUF_SIZE];
        char line[BUF_SIZE];

        while (recv_msg(sv[0], incoming, sizeof(incoming)) > 0) {
            printf("[Parinte a primit]: %s", incoming);
            if (fgets(line, sizeof(line), f) != NULL) {
                if (send_msg(sv[0], line) < 0) {
                    perror("parent send_msg");
                    break;
                }
            } else {
                break;
            }
        }

        fclose(f);
        close(sv[0]);
        wait(NULL);
    }

    return 0;
}
