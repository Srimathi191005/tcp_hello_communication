#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sock_fd;

    struct sockaddr_in server_addr;

    char buffer[1024] = {0};


    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(sock_fd < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Socket created successfully\n");


    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET,
              "127.0.0.1",
              &server_addr.sin_addr);


    if(connect(sock_fd,
              (struct sockaddr *)&server_addr,
              sizeof(server_addr)) < 0)
    {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to server\n");


    send(sock_fd,
         "Hello Server",
         strlen("Hello Server"),
         0);


    recv(sock_fd, buffer, sizeof(buffer), 0);

    printf("Server Reply: %s\n", buffer);

    close(sock_fd);

    return 0;
}
