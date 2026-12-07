/**********************************************
*  @file bankServer.c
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
    char input[LINE_LEN], message[LINE_LEN + 10], ans[LINE_LEN];
    int sockInt = 0;
    int *sock = &sockInt;
    client_init(sock);

    int accNum = 0;
    bool settingAccountNum = true;

    while (strcmp(input,"exit\n")) // processing loop
    {
        //Only runs if account number is not set
        //Runs until a valid account it sent
        while (settingAccountNum)
        {
            printf("Enter account number: ");
            fgets(input, LINE_LEN, stdin);
            char *endptr;
            accNum = strtod(input, &endptr);
            if (input == endptr)
            {
                if (!strcmp(input, "exit\n"))
                {
                    write(*sock, "-1 exit\n", 9);
                    return 0;
                }
                printf("Invalid account number (must be an integer)\n");
            }
            else
            {
                char accStr[LINE_LEN];
                sprintf(accStr, "%d accountNumber", accNum);
                write(*sock, accStr, LINE_LEN);
                read(*sock, ans, LINE_LEN);
                printf("%s\n", ans);
                if (strcmp(ans, "Out of space. Only 5 accounts can be used per session"))
                {
                    settingAccountNum = false;
                }
                else
                {
                    printf("Enter 'exit' to quit the program and start a new session\n");
                }
            }
        }

        //Regular commands
        printf("Enter command (withdrawal <amount>, deposit <amount>, balance, logout, exit): ");
        bzero(input, LINE_LEN);
        fgets(input, LINE_LEN, stdin);
        sprintf(message, "%d %s", accNum, input);
        write(*sock, message, LINE_LEN);
        read(*sock, ans, LINE_LEN);
        printf("%s\n", ans);
        if (strstr(ans, "Logging out of account"))
        {
            settingAccountNum = true;
        }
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
    printf("Successfully connected to server\n\n");    
}