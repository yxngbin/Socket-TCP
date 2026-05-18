// TCP_Server.cpp
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TPORTIN 10000
#define BUF_SIZE 1024
#define QUEUE_LIMIT 1

int main()
{
    int serverSocket;
    struct sockaddr_in serverAddr;
    
    int clientSocket;
    struct sockaddr_in clientAddr;
    socklen_t clientAddrLength;

    char buff[BUF_SIZE];
    setbuf(stdout, NULL);

    if((serverSocket = socket(AF_INET, SOCK_STREAM, 0))<0)
    {
        printf("Socket Failed!\n");
        return -1;
    }

    memset(&serverAddr, 0x00, sizeof(serverAddr));

    serverAddr.sin_family=AF_INET;                  // IPv4
    serverAddr.sin_addr.s_addr = INADDR_ANY;        // receive IP(Ubuntu IP)
    serverAddr.sin_port = htons(TPORTIN);           // PORT

    if(bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr))<0)
    {
        printf("Bind Failed!\n");
        return -2;
    }

    if(listen(serverSocket, QUEUE_LIMIT)<0)
    {
        printf("Listen Failed!\n");
        return -3;
    }

    clientAddrLength = sizeof(clientAddr);

    while(1)
    {
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLength);
        if(clientSocket>0)
        {
            break;
        }
    }

    printf("Connected with client\n");

    while(1)
    {
        int trecvL = recv(clientSocket, buff, BUF_SIZE, 0);

        if(trecvL<0)
        {
            printf("Error\n");
            break;
        }
        else if(trecvL==0)
        {
            printf("Client Disconnected\n");
            break;
        }

        printf("Packet: ");
        for(int i =0; i <trecvL; i++)
        {
            printf("0x%02X ", buff[i]);
        }
        printf("\n");
    }

    close(clientSocket);
    close(serverSocket);

    return 0;

}