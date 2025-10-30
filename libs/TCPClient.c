#include "TCPClient.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>





int TCPClient_Initialize(TCPClient** tcp_clientPtr, const char* hostname, int port)
{
    *tcp_clientPtr = (TCPClient*)malloc(sizeof(TCPClient));

    if (*tcp_clientPtr == NULL)
    {
        return -1; 
    }

    (*tcp_clientPtr)->hostname = hostname;
    (*tcp_clientPtr)->port = port;
    (*tcp_clientPtr)->client_sock = -1; 

    return 0;
}


int TCPClient_Connect(TCPClient* tcp_client)
{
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
        return -1; 
    }

    for(struct addrinfo* ptr = res; ptr != NULL; ptr = ptr->ai_next)
    {
        sockfd = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        if (sockfd == -1)
        {
            continue; 
        }

        if (connect(sockfd, ptr->ai_addr, ptr->ai_addrlen) == -1)
        {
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