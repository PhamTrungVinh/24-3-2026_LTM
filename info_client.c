#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int client = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));

    int ret = connect(client, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        perror("connect() failed");
        return 1;
    }

    printf("Connected to %s:%s\n", argv[1], argv[2]);

    DIR *dir = opendir("/home/vinh/vinh/LTM");
    struct dirent *entry;

    char path[1024];
    struct stat st;
    char buffer[BUFFER_SIZE];
    char *base = "/home/vinh/vinh/LTM";
    send(client, base, strlen(base), 0);
    send(client, "\n", 1, 0);   // kết thúc dòng

    while ((entry = readdir(dir)) != NULL) {

        // bỏ . và ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // tạo full path
        snprintf(path, sizeof(path), "/home/vinh/vinh/LTM/%s", entry->d_name);

        // lấy thông tin file
        if (stat(path, &st) == 0) {

            // chỉ lấy file thường (tránh thư mục)
            if (S_ISREG(st.st_mode)) {

                printf("%s (%ld bytes)\n", entry->d_name, st.st_size);

                // gửi "tên + size"
                snprintf(buffer, sizeof(buffer), "%s %ld\n", entry->d_name, st.st_size);
                send(client, buffer, strlen(buffer), 0);
            }
        }
    }

    closedir(dir);
    close(client);
    return 0;
}