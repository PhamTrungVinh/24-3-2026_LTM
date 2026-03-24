#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("UDP Echo Server listening on port %d...\n", PORT);

    while (1) {
        int bytes = recvfrom(sockfd, buffer, BUF_SIZE - 1, 0,
                             (struct sockaddr*)&client_addr, &addr_len);

        if (bytes < 0) continue;

        buffer[bytes] = '\0';

        printf("Received: %s\n", buffer);

        // gửi lại đúng dữ liệu nhận được
        sendto(sockfd, buffer, bytes, 0,
               (struct sockaddr*)&client_addr, addr_len);
    }

    close(sockfd);
    return 0;
}