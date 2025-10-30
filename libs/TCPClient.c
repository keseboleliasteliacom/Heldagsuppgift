#include "TCPClient.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>


int TCPClient_SetCallbacks(TCPClient* tcp_client);


int TCPClient_Initialize(TCPClient** tcp_clientPtr, const char* hostname, int port)
{
    TCPClient* tcp_client = (TCPClient*)malloc(sizeof(TCPClient));

    if (tcp_client == NULL)
    {
        return -1; 
    }

    (tcp_client)->hostname = hostname;
    (tcp_client)->port = port;
    (tcp_client)->client_sock = -1;
    TCPClient_SetCallbacks(tcp_client);

    *tcp_clientPtr = tcp_client;
    return 0;
}


int TCPClient_Connect(TCPClient* tcp_client)
{
    printf("Connecting to %s:%d...\n", tcp_client->hostname, tcp_client->port);
    struct addrinfo hints;
    struct addrinfo* res;
    char port_str[6];
    int sockfd = -1;


    memset(&hints, 0, sizeof(hints));
    snprintf(port_str, sizeof(port_str), "%d", tcp_client->port);

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    if(getaddrinfo(tcp_client->hostname, port_str, &hints, &res) != 0)
    {
        printf("getaddrinfo failed\n");
        return -1; 
    }

    printf("Attempting to connect...\n");
    for(struct addrinfo* ptr = res; ptr != NULL; ptr = ptr->ai_next)
    {
        sockfd = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        printf("Socket created\n");
        if (sockfd == -1)
        {
            printf("Socket creation failed\n");
            continue; 
        }
        printf("Attempting to connect to address...\n");
        if (connect(sockfd, ptr->ai_addr, ptr->ai_addrlen) == -1)
        {
            printf("Connection attempt failed\n");
            close(sockfd);
            continue; 
        }
        break; 
    }

    freeaddrinfo(res);

    if (sockfd == -1)
    {
        return -1; 
    }
    printf("Connected to %s:%d\n", tcp_client->hostname, tcp_client->port);
    tcp_client->client_sock = sockfd;
    return 0;
}

int TCPClient_Read(TCPClient* tcp_client, void* buffer, int length)
{
    return recv(tcp_client->client_sock, (uint8_t*)buffer, length, 0);
}

int TCPClient_Write(TCPClient* tcp_client, void* buffer, int length)
{
    return send(tcp_client->client_sock, (uint8_t*)buffer, length, 0);
}

void TCPClient_Dispose(TCPClient** tcp_clientPtr)
{
    close((*tcp_clientPtr)->client_sock);
    free(*tcp_clientPtr);
    *tcp_clientPtr = NULL;
}

int TCPClient_SetCallbacks(TCPClient* tcp_client)
{
    tcp_client->connect = TCPClient_Connect;
    tcp_client->send = TCPClient_Write;
    tcp_client->receive = TCPClient_Read;
    tcp_client->close = TCPClient_Dispose;
    return 0;
}