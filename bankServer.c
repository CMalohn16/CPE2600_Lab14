/**********************************************
*  @file bankServer.c
*  @brief Server for bank accounts using TCP socket
*  @author Charlie Malohn
*  @date 12/3/2026
*  @class CPE2600 - 121
***********************************************/  

#include "bankActions.h"

// define some constants 
#define LINE_LEN 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"
#define BUFLEN 256
#define TIME_LEN 100

int main (void)
{
    struct sockaddr_in client_addr;
    int mysock, csock, len;
    unsigned int addrLen;
    char line[LINE_LEN];

    FILE *log_fd;
    log_fd = fopen("bankLog.log", "w");

    account accounts[MAX_ACCOUNTS];
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        accounts[i].number = -1;
        accounts[i].balance = 1000;
    }
    int activeAccountNum = -1;
    account *activeAccount = accounts;

    server_init(&mysock);
    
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

        char *accNumTok;
        char *cmdTok;
        cmdTok = "temporary command";
        char *argTok;

        while(strcmp(cmdTok, "exit"))
        {
            //Receive from client
            len = recvfrom(csock, line, LINE_LEN, 0, NULL, NULL);
            if (len == 0)
            {
                break;
            }
            //Get tokens
            accNumTok = strtok(line, " \n");
            if (accNumTok)
            {
                accNumTok[strlen(accNumTok)] = '\0';
            }
            cmdTok = strtok(NULL, " \n");
            if (cmdTok)
            {
                cmdTok[strlen(cmdTok)] = '\0';
            }
            else
            {
                cmdTok = "NoCommand";
            }
            argTok = strtok(NULL, " \n");
            if (argTok)
            {
                argTok[strlen(argTok)] = '\0';
            }

            //show the tokens
            //printf("Account: %s, Cmd: %s, Arg: %s\n", accNumTok, cmdTok, argTok);
            

            char response[LINE_LEN];
            activeAccountNum = atoi(accNumTok);

            //Add account to list if needed
            if (!strcmp(cmdTok, "accountNumber"))
            {
                activeAccountNum = switchAccount(activeAccountNum, accounts);
                if (activeAccountNum == -1)
                {
                    sprintf(response, "Out of space. Only 5 accounts can be used per session");
                }
                else
                {
                    sprintf(response, "Successfully signed into account %d", activeAccountNum);
                }
            }
            //Ensure account exists
            else if (getAccount(activeAccountNum, accounts, &activeAccount) == 1)
            {
                strcpy(response, "Unable to find account");
                strcpy(cmdTok, "AccountError");
            }
            else
            {
                //Default Response
                strcpy(response, "Unknown Command");
            }
            
            if (!strcmp(cmdTok, "logout"))
            {
                sprintf(response, "Logging out of account %d", activeAccountNum);
            }
            else if (!strcmp(cmdTok, "exit"))
            {
                sprintf(response, "Exiting...");
            }
            else if (!strcmp(cmdTok, "deposit"))
            {
                double amount;
                if (!argTok)
                {
                    amount = 0;
                }
                else
                {
                    amount = atof(argTok);
                }
                if (deposit(activeAccount, amount) == 0)
                {
                    sprintf(response, "Successfully deposited $%.2f. New balance: $%.2f", 
                        amount, 
                        checkBalance(activeAccount));

                    char timeBuf[TIME_LEN];
                    formatTime(timeBuf, TIME_LEN);
                    fprintf(log_fd, "%s", timeBuf);

                    fprintf(log_fd, " - Account: %d; Successful Deposit of $%.2f; New Balance: $%.2f\n",
                        activeAccountNum, 
                        amount, 
                        checkBalance(activeAccount));

                }
            }
            else if (!strcmp(cmdTok, "withdrawal"))
            {
                double amount;
                if (!argTok)
                {
                    amount = 0;
                }
                else
                {
                    amount = atof(argTok);
                }
                if (withdraw(activeAccount, amount) == 1)
                {
                    sprintf(response, "Insufficient funds. Current balance: $%.2f", 
                        checkBalance(activeAccount)
                    );
                }
                else
                {
                    sprintf(response, "Successfully withdrew $%.2f. New balance: $%.2f", 
                        amount, 
                        checkBalance(activeAccount)
                    );

                    char timeBuf[TIME_LEN];
                    formatTime(timeBuf, TIME_LEN);
                    fprintf(log_fd, "%s", timeBuf);

                    fprintf(log_fd, " - Account: %d; Successful Withdrawal of $%.2f; New Balance: $%.2f\n",
                        activeAccountNum, 
                        amount, 
                        checkBalance(activeAccount));
                }
            }
            else if (!strcmp(cmdTok, "balance"))
            {
                sprintf(response, "Current balance: $%.2f", 
                    checkBalance(activeAccount)
                );
            }
            // write back to client
            len = sendto(csock, response, LINE_LEN, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
        }
        //Shut down and close socket
        shutdown(csock, SHUT_RDWR);
        close(csock);

        //Close log file
        fclose(log_fd);

        return 0;
    }
}