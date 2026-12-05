/* Lab 7 - Ex 1: Parinte -> Copil (suma numerelor prin pipe anonim)
 * Compilare: cc -Wall -Wextra pipe_sum.c -o pipe_sum
 * Rulare:    ./pipe_sum 10 20 30 40   (sau ./pipe_sum pentru lista implicita)
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        return errno;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        return errno;
    }

    if (pid == 0) {
        /* Proces copil: citeste numerele si calculeaza suma */
        close(fd[1]);

        long sum = 0;
        int val;
        ssize_t n;
        while ((n = read(fd[0], &val, sizeof(val))) == (ssize_t)sizeof(val)) {
            sum += val;
        }
        if (n < 0) {
            perror("read");
            close(fd[0]);
            return errno;
        }

        printf("Copil: suma numerelor primite = %ld\n", sum);
        close(fd[0]);
    } else {
        /* Proces parinte: trimite lista de numere prin pipe */
        close(fd[0]);

        int default_nums[] = {10, 20, 30, 40, 50};
        int count = (argc > 1) ? (argc - 1) : (int)(sizeof(default_nums) / sizeof(default_nums[0]));

        printf("Parinte: trimit %d numere:", count);
        for (int i = 0; i < count; i++) {
            int val = (argc > 1) ? atoi(argv[i + 1]) : default_nums[i];
            printf(" %d", val);
            if (write(fd[1], &val, sizeof(val)) != (ssize_t)sizeof(val)) {
                perror("write");
                close(fd[1]);
                return errno;
            }
        }
        printf("\n");

        close(fd[1]); /* inchiderea capatului de scriere trimite EOF copilului */
        wait(NULL);
    }

    return 0;
}
