/**********************************************
*  @file TCP bankServer.c
*  @brief Client interface for bank accounts using TCP socket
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
#include <stdbool.h>
// define some constants 
#define LINE_LEN 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1" //$hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234

void client_init();

int main (void)
{
    char input[LINE_LEN], ans[LINE_LEN];
    int sockInt = 0;
    int *sock = &sockInt;
    client_init(sock);

    bool settingAccountNum = true;
    while (settingAccountNum)
    {
        printf("Enter account number: ");
        fgets(input, LINE_LEN, stdin);
        int accNum = 0;
        int *numptr = &accNum;
        char *endptr;
        *numptr = strtod(input, &endptr);
        if (input == endptr)
        {
            printf("Invalid account number (must be an integer)\n");
        }
        else
        {
            settingAccountNum = false;
            printf("Using account %d\n", accNum);

            char accStr[LINE_LEN];
            sprintf(accStr, "accountNumber %d", accNum);
            write(*sock, accStr, LINE_LEN);
            printf("client wrote %s\n", accStr);
            read(*sock, ans, LINE_LEN);
            printf("client read %s\n", ans);
        }
    }

    while (strcmp(input,"exit\n")) // processing loop
    {
        printf("Enter command (withdrawal <amount>, deposit <amount>, balance, exit): ");
        bzero(input, LINE_LEN);
        fgets(input, LINE_LEN, stdin);
        write(*sock, input, LINE_LEN);
        printf("client wrote %s\n", input);
        read(*sock, ans, LINE_LEN);
        printf("client read %s\n", ans);
    }
    
    return 0;
}

void client_init(int *sock)
{
    struct sockaddr_in server_addr;

    //create stream socket
    *sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (*sock < 0)
    {
        perror("Socket call failed");
        exit(1);
    }

    //fill server address with host IP and Port number
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
    server_addr.sin_port = htons(SERVER_PORT);

    //connect to server
    int connectCode = connect(*sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (connectCode < 0) 
    {
        perror("Failed to connect to server");
        exit(1);
    }
    printf("Successfully connected to server\n");    
}