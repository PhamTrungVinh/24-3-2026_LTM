#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int port = atoi(argv[1]);

    // Tạo socket server
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    // bind + listen
    bind(server, (struct sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    printf("Server listening on port %d...\n", port);

    while (1) {
        int client = accept(server, NULL, NULL);
        printf("Client connected\n");

        char buffer[BUFFER_SIZE];
        int len;
        while ((len = recv(client, buffer, BUFFER_SIZE-1, 0)) > 0) {
            buffer[len] = '\0';
            printf("%s", buffer);
        }
        close(client);
        printf("Client disconnected\n");
    }

    close(server);
    return 0;
}