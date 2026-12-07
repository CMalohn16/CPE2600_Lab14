#include "account.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 1234
#define MAX_ACCOUNTS 5

void server_init(int *sock);
int switchAccount(int accNum, account *accounts);
int getAccount(int accNum, account *accounts, account **foundAddr);
int deposit(account *acc, double amount);
int withdraw(account *acc, double amount);
double checkBalance(account *acc);
void formatTime(char *buffer, int buf_size);