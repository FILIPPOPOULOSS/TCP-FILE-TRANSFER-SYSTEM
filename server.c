#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size = sizeof(client_addr);

    char filename[BUFFER_SIZE];
    char filepath[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created successfully.\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Bind successful.\n");

    listen(server_fd, 5);
    printf("Server listening on port %d...\n", PORT);

    while (1) {
        client_sock = accept(server_fd, (struct sockaddr*)&client_addr, &client_size);

        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected.\n");

        memset(filename, 0, BUFFER_SIZE);
        memset(filepath, 0, BUFFER_SIZE);

        int name_len = recv(client_sock, filename, BUFFER_SIZE - 1, 0);

        if (name_len <= 0) {
            perror("Filename receive failed");
            close(client_sock);
            continue;
        }

        filename[name_len] = '\0';

        sprintf(filepath, "server_files/%s", filename);

        printf("Client requested file: %s\n", filepath);

        FILE *file = fopen(filepath, "rb");

        if (file == NULL) {
            perror("File not found");
            close(client_sock);
            continue;
        }

        int bytes_read;

        while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
            send(client_sock, buffer, bytes_read, 0);
        }

        fclose(file);
        close(client_sock);

        printf("File sent successfully.\n");
    }

    close(server_fd);

    return 0;
}

