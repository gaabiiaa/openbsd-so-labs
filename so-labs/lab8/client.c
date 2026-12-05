/* Lab 8 - Ex 2: Client TCP echo compatibil cu server.c
 * Compilare: cc -Wall -Wextra client.c -o client
 * Rulare:    ./client   (cu ./server pornit in alt terminal)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define SERVER_IP "127.0.0.1"
#define PORT 5000
#define BUF_SIZE 1024

int main(void) {
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in srv_addr;
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER_IP, &srv_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    if (connect(sock_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("connect");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%d. Type messages (Ctrl+D to quit):\n", SERVER_IP, PORT);

    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    while (fgets(send_buf, sizeof(send_buf), stdin) != NULL) {
        size_t len = strlen(send_buf);
        if (send(sock_fd, send_buf, len, 0) < 0) {
            perror("send");
            break;
        }

        ssize_t n = recv(sock_fd, recv_buf, sizeof(recv_buf) - 1, 0);
        if (n < 0) {
            perror("recv");
            break;
        } else if (n == 0) {
            printf("Server closed connection.\n");
            break;
        }

        recv_buf[n] = '\0';
        printf("Echo: %s", recv_buf);
    }

    close(sock_fd);
    return 0;
}
