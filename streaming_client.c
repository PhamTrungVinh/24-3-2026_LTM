#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    char send_buf[BUF_SIZE];

    while (1) {
        printf("Nhap du lieu: ");
        fflush(stdout);

        // đọc từ bàn phím
        if (fgets(send_buf, BUF_SIZE, stdin) == NULL) break;

        // bỏ ký tự '\n'
        send_buf[strcspn(send_buf, "\n")] = '\0';

        // nếu nhập rỗng thì bỏ qua
        if (strlen(send_buf) == 0) continue;

        send(sockfd, send_buf, strlen(send_buf), 0);
    }

    close(sockfd);
    return 0;
}