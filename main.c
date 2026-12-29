#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>

void send_page(int client, const char *file);
void send_all(int client, const char *data, size_t length);

int main(){

    int server = socket(AF_INET, SOCK_STREAM, 0);
    int client;

    if(server == -1){
        perror("socket");
        return 1;
    }
    else{
        printf("%d\n", server);
    }

    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    struct sockaddr_in address = {0};
    address.sin_family = AF_INET;
    address.sin_port = htons(8000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    int result = bind(server, (struct sockaddr*)&address, sizeof(address));

    if(result == -1){
        perror("bind");
        return 1;
    }
    else{
        printf("bound to port 8000\n");
    }

    int listening = listen(server, 5);

    if(listening == -1){
        perror("listen");
        return 1;
    }
    else{
        printf("listening\n");
    }

    signal(SIGCHLD, SIG_IGN);
    while(1){
        printf("waiting for a browser...\n");
        client = accept(server, NULL, NULL);

        if(client == -1){
            perror("accept");
            return 1;
        }
        else{
            printf("someone connected\n");
            printf("%d\n", client);
        }

        pid_t ws = fork();
        if(ws == 0){
            ssize_t n;
            char request[4096] = {0};
            n = read(client, request, sizeof(request) - 1);
            if(n <= 0){
                close(client);
                exit(0);
            }
            printf("%s\n", request);

            if(strncmp(request, "GET / ", 6) ==  0){
                send_page(client, "index.html");
                close(client);
            }
            else if(strncmp(request, "GET /about ", 11) == 0){
                send_page(client, "about.html");
                close(client);
            }
            else{
                char *response = "HTTP/1.1 404 Not Found\r\n"
                                "Content-Type: text/plain\r\n"
                                "\r\n"
                                "Page not found!";

                send_all(client, response, strlen(response));
                close(client);
            }
            exit(0);
        }
        else{
            close(client);
        }
    }                 
    return 0;
}

void send_page(int client, const char *webpage){
    int file = open(webpage, O_RDONLY);
    if(file == -1){
        perror("open");
        char *response = "HTTP/1.1 404 Not Found\r\n"
                         "Content-Type: text/plain\r\n"
                         "\r\n"
                         "Page not found!";

        send_all(client, response, strlen(response));
        return;
    }
    
    ssize_t n;
    char page[4096] = {0};
    n = read(file, page, sizeof(page) - 1);
    if(n == -1){
        perror("read");
        close(file);
        return;
    }
    close(file);
    printf("%s\n", page);

    char *response = "HTTP/1.1 200 OK\r\n"
                     "Content-Type: text/html\r\n"
                     "\r\n";
                
    send_all(client, response, strlen(response));
    send_all(client, page, (size_t)n);
}

void send_all(int client, const char *data, size_t length){
    size_t sent = 0;
    ssize_t n;
    while(sent < length){
        n = write(client, data + sent, length - sent);
        if(n <= 0){
            return;
        }
        else{
            sent += (size_t)n;
        }
    }
}
