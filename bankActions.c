#include "bankActions.h"

void server_init(int *sock)
{
    struct sockaddr_in server_addr;
    //create stream socket
    *sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (*sock < 0)
    {
        perror("socket call failed\n");
        exit(1);
    }
    int opt = 1;
    setsockopt(*sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    //fill server address with host IP and Port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);
    //bind the socket
    int r = bind(*sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (r<0)
    {
        perror("bind failed\n");
        exit(1);
    }
    listen(*sock, 5); // queue length of 5
}


int switchAccount(int accNum, account *accounts)
{
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        if (accounts[i].number == -1)
        {
            accounts[i].number = accNum;
        }
        if (accounts[i].number == accNum)
        {
            return accNum;
        }
    }
    return -1;
}

// -1 account not found
double deposit(int accNum, account *accounts, double amount)
{
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        if (accounts[i].number == accNum)
        {
            accounts[i].balance += amount;
            return amount;
        }
    }
    return -1;
}

// -1 account not found
// -2 insufficient funds
double withdraw(int accNum, account *accounts, double amount)
{
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        if (accounts[i].number == accNum)
        {
            if (accounts[i].balance >= amount)
            {
                accounts[i].balance -= amount;
                return amount;
            }
            else
            {
                return -2;
            }
        }
    }
    return -1;
}

// -1 account not found
double checkBalance(int accNum, account *accounts)
{
    for (int i = 0; i < MAX_ACCOUNTS; i++)
    {
        if (accounts[i].number == accNum)
        {
            return accounts[i].balance;
        }
    }
    return -1;
}

/**
* @brief Converts timespec into a readable string
* @param timespec Time to convert
* @param buffer String to store the result 
* @param buf_size Size of result buffer
*/
void formatTime(char *buffer, int buf_size) {
    struct timespec ts;
    struct tm *timeinfo;
    // Get current time
    clock_gettime(CLOCK_REALTIME, &ts);
    time_t seconds = ts.tv_sec;
    // Convert to local time
    timeinfo = localtime(&seconds);
    strcpy(buffer, asctime(timeinfo));
}