#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);

    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    while (1) {
        printf("Nhap: ");
        fflush(stdout);

        if (fgets(send_buf, BUF_SIZE, stdin) == NULL) break;

        send_buf[strcspn(send_buf, "\n")] = '\0';

        sendto(sockfd, send_buf, strlen(send_buf), 0,
               (struct sockaddr*)&server_addr, addr_len);

        int bytes = recvfrom(sockfd, recv_buf, BUF_SIZE - 1, 0,
                             NULL, NULL);

        recv_buf[bytes] = '\0';

        printf("Echo: %s\n", recv_buf);
    }

    close(sockfd);
    return 0;
}