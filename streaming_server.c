#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define BUF_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("Server listening on port %d...\n", PORT);

    client_fd = accept(server_fd, NULL, NULL);

    char recv_buf[BUF_SIZE];
    char buffer[BUF_SIZE * 2] = ""; // buffer nối
    int count = 0;

    while (1) {
        int bytes = recv(client_fd, recv_buf, BUF_SIZE - 1, 0);
        if (bytes <= 0) break;

        recv_buf[bytes] = '\0';

        // nối vào buffer
        strcat(buffer, recv_buf);

        // tìm chuỗi
        char *pos;
        while ((pos = strstr(buffer, "0123456789")) != NULL) {
            count++;
            // dịch buffer sau khi tìm thấy
            memmove(buffer, pos + 10, strlen(pos + 10) + 1);
        }

        // giữ lại tối đa 9 ký tự cuối
        int len = strlen(buffer);
        if (len > 9) {
            memmove(buffer, buffer + len - 9, 10);
        }

        printf("Count = %d\n", count);
    }

    close(client_fd);
    close(server_fd);
    return 0;
}