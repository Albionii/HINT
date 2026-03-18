#include <string.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 9000
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]){
    int tcp_socket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (tcp_socket < 0){
        perror("Failed to create tcp socket");
        return 1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    int bind_value = bind(tcp_socket, (const struct sockaddr*)&address, sizeof(address));
    if (bind_value < 0) {
        perror("Failed to bind to tcp socket");
        return 1;
    }

    printf("binding succeeded!\n");

    if (listen(tcp_socket, 5) < 0) {
        perror("Listening failed!");
        return 1;
    }

    printf("Server is listening in port %d ...\n", PORT);

    struct sockaddr_in client_address;
    int addr_size = sizeof(client_address);
    while (1){
        printf("Waiting for connection ... \n");
        int accp_socket = accept(
           tcp_socket,
           (struct sockaddr *)&client_address,
           (socklen_t *) &addr_size
        );

       if (accp_socket < 0) {
           perror("Accept failed!");
           return 1;
       }
       char *body = "<!DOCTYPE html><html><body><h1>Hello Bro!</h1></body></html>";
       int body_len = strlen(body);
       char response[BUFFER_SIZE];

       snprintf(
           response,
           BUFFER_SIZE,
           "HTTP/1.1 200 NOTOK\r\n"
           "Content-Type: text/html\r\n"
           "Content-Length: %d\r\n"
           "\r\n"
           "%s",
           body_len,
           body
       );

       ssize_t write_sock = write(accp_socket, response, strlen(response));
       close(accp_socket);

    }

    return 0;
}
