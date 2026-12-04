/**********************************************
*  @file TCP bankServer.c
*  @brief Server for bank accounts using TCP socket
*  @author Charlie Malohn
*  @date 12/3/2026
*  @class CPE2600 - 121
***********************************************/  

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// define some constants 
#define LINE_LEN 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"
#define BUFLEN 256
#define SERVER_PORT 1234

char line[BUFLEN];
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, len;
unsigned int addrLen;

void server_init();

int main (void)
{
    char line[LINE_LEN];
    server_init();
    while (1) //Try to accept a client request
    {
        printf("server: accepting new connection ...\n");
        addrLen = sizeof(client_addr);
        csock = accept(mysock, (struct sockaddr *)&client_addr, &addrLen);
        if (csock < 0)
        {
            printf("server accept error \n");
        }
        printf("server accepted a client connection from \n");
        printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char *cmdTok;
        cmdTok = "temporary command\0";
        char *argTok;

        while(strcmp(cmdTok, "exit"))
        {
            len = recvfrom(csock, line, LINE_LEN, 0, NULL, NULL);
            if (len == 0)
            {
                printf("server client died, server loops\n");
                close(csock);
                break;
            }
            cmdTok = strtok(line, " \n");
            if (cmdTok)
            {
                cmdTok[strlen(cmdTok)] = '\0';
            }
            argTok = strtok(NULL, " \n");
            if (argTok)
            {
                argTok[strlen(argTok)] = '\0';
            }

            //show the tokens
            printf("Cmd: %s, Arg: %s\n", cmdTok, argTok);
            // write back to client
            len = sendto(csock, line, LINE_LEN, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
            printf("server wrote %s\n", line);
        }
        //Shut down and close socket
        shutdown(csock, SHUT_RDWR);
        close(csock);
        return 0;
    }
}

void server_init()
{
    printf("create stream socket\n");
    mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mysock < 0)
    {
        printf("socket call failed\n");
        exit(1);
    }
    int opt = 1;
    setsockopt(mysock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    printf("fill server address with host IP and Port number\n");
    server_addr.sin_family = AF_INET;
    //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);
    printf("bind the socket\n");
    r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0)
    {
        perror("bind failed\n");
        exit(1);
    }
    printf("server is listening  ...\n");
    listen(mysock, 5); // queue length of 5
    printf("server init done\n");
}