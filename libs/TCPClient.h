#ifndef TCPCLIENT_H
#define TCPCLIENT_H


#define _POSIX_C_SOURCE 200809L
typedef struct
{
    int client_sock;
    const char* hostname;
    int port;   
}TCPClient;





int TCPClient_Initialize(TCPClient** tcp_clientPtr, const char* hostname, int port);

int TCPClient_Connect(TCPClient* tcp_client);

int TCPClient_Read(TCPClient* tcp_client, void* buffer, int length);

int TCPClient_Write(TCPClient* tcp_client, void* buffer, int length);

void TCPClient_Dispose(TCPClient** tcp_clientPtr);




#endif