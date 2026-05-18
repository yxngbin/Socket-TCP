// TCP_Client.cpp
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#define TIP "127.0.0.1"
#define TPORTOUT 10000

int main()
{
    int clientSocket;
    struct sockaddr_in serverAddr;
    char Data[100];

    setbuf(stdout, NULL);

    if((clientSocket = socket(AF_INET, SOCK_STREAM, 0)) <0)
    {
        printf("Socket Failed!\n");
        return -1;
    }

    memset(&serverAddr, 0x00, sizeof(serverAddr));

    serverAddr.sin_family=AF_INET;                   // IPv4
    serverAddr.sin_addr.s_addr = inet_addr(TIP);      // IP
    serverAddr.sin_port = htons(TPORTOUT);            // PORT

    if(connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr))<0)
    {
        printf("Connect Failed!\n");
        return -2;
    }

    while(1)
    {
        printf("Input: ");
        if(fgets(Data, sizeof(Data), stdin)==NULL)
        {
            break;
        }
        
        Data[strcspn(Data, "\n")] =0;

        if(strcmp(Data, "exit") == 0)
        {
            printf("Exit\n");
            break;
        }

        if(send(clientSocket, Data, strlen(Data), 0)<0)
        {
            printf("Send Failed!\n");
            return -3;
        }
    }

    close(clientSocket);

    return 0;
}