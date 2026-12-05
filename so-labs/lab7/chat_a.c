/* Lab 7 - Ex 2: Chat cu doua FIFO-uri (Terminal A)
 * fifo1: A -> B
 * fifo2: B -> A
 * Compilare: cc -Wall -Wextra chat_a.c -o chat_a
 * Rulare:    ./chat_a  (in Terminal 1, impreuna cu ./chat_b in Terminal 2)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <errno.h>

#define FIFO_A_TO_B "fifo1"
#define FIFO_B_TO_A "fifo2"
#define BUF_SIZE 256

int main(void) {
    if (mkfifo(FIFO_A_TO_B, 0666) < 0 && errno != EEXIST) {
        perror("mkfifo fifo1");
        return errno;
    }
    if (mkfifo(FIFO_B_TO_A, 0666) < 0 && errno != EEXIST) {
        perror("mkfifo fifo2");
        return errno;
    }

    printf("[A] Astept conectarea lui B...\n");
    /* Ordinea de deschidere trebuie sa corespunda cu chat_b pentru a evita deadlock */
    int fd_write = open(FIFO_A_TO_B, O_WRONLY);
    if (fd_write < 0) {
        perror("open fifo1");
        return errno;
    }
    int fd_read = open(FIFO_B_TO_A, O_RDONLY);
    if (fd_read < 0) {
        perror("open fifo2");
        close(fd_write);
        return errno;
    }

    printf("[A] Conectat! Scrie mesaje (sau 'exit' pentru iesire).\n");

    char buf[BUF_SIZE];
    int maxfd = (fd_read > STDIN_FILENO ? fd_read : STDIN_FILENO) + 1;

    while (1) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);
        FD_SET(fd_read, &rfds);

        if (select(maxfd, &rfds, NULL, NULL, NULL) < 0) {
            perror("select");
            break;
        }

        if (FD_ISSET(STDIN_FILENO, &rfds)) {
            if (fgets(buf, sizeof(buf), stdin) == NULL) {
                break;
            }
            if (write(fd_write, buf, strlen(buf)) < 0) {
                perror("write");
                break;
            }
            if (strncmp(buf, "exit", 4) == 0 && (buf[4] == '\n' || buf[4] == '\0')) {
                break;
            }
        }

        if (FD_ISSET(fd_read, &rfds)) {
            ssize_t n = read(fd_read, buf, sizeof(buf) - 1);
            if (n < 0) {
                perror("read");
                break;
            } else if (n == 0) {
                printf("[A] B a inchis conversatia.\n");
                break;
            }
            buf[n] = '\0';
            printf("B: %s", buf);
            if (strncmp(buf, "exit", 4) == 0 && (buf[4] == '\n' || buf[4] == '\0')) {
                printf("[A] B a iesit din chat.\n");
                break;
            }
        }
    }

    close(fd_write);
    close(fd_read);
    return 0;
}
