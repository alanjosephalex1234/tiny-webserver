#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>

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
            char request[4096] = {0};
            read(client, request, sizeof(request) - 1);
            printf("%s\n", request);

            if(strncmp(request, "GET / ", 6) ==  0){
                int file = open("index.html", O_RDONLY);
                char page[4096] = {0};
                read(file, page, sizeof(page) - 1);
                close(file);
                printf("%s\n", page);

                char *response = "HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "\r\n";
                
                write(client, response, strlen(response));
                write(client, page, strlen(page));
                close(client);
            }
            else if(strncmp(request, "GET /about ", 11) == 0){
                int file = open("about.html", O_RDONLY);
                char page[4096] = {0};
                read(file, page, sizeof(page) - 1);
                close(file);
                printf("%s\n", page);

                char *response = "HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "\r\n";
                
                write(client, response, strlen(response));
                write(client, page, strlen(page));
                close(client);
            }
            else{
                char *response = "HTTP/1.1 404 Not Found\r\n"
                                "Content-Type: text/plain\r\n"
                                "\r\n"
                                "Page not found!";

                write(client, response, strlen(response));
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