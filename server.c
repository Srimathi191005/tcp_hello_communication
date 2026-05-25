#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;

    struct sockaddr_in server_addr, client_addr;

    char buffer[1024] = {0};

    socklen_t addr_len = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd < 0)
    {
        printf("Socket creation failed\n");
        return 1;
    }

    printf("Socket created successfully\n");


    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;


    if(bind(server_fd,
           (struct sockaddr *)&server_addr,
           sizeof(server_addr)) < 0)
    {
        printf("Bind failed\n");
        return 1;
    }

    printf("Bind successful\n");


    listen(server_fd, 5);

    printf("Waiting for client...\n");


    client_fd = accept(server_fd,
                      (struct sockaddr *)&client_addr,
                      &addr_len);

    printf("Client Connected: %s\n",
           inet_ntoa(client_addr.sin_addr));

    recv(client_fd, buffer, sizeof(buffer), 0);

    printf("Received: %s\n", buffer);


    send(client_fd,
         "Hello Client",
         strlen("Hello Client"),
         0);

    close(client_fd);
    close(server_fd);

    return 0;
}
