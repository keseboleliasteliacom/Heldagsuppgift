#ifndef TCPCLIENT_H
#define TCPCLIENT_H


#define _POSIX_C_SOURCE 200809L

typedef struct TCPClient TCPClient;

typedef int (*tcp_connect_cb)(TCPClient* tcp_client);
typedef int (*tcp_send_cb)(TCPClient* tcp_client, const void* buffer, int length);
typedef int (*tcp_receive_cb)(TCPClient* tcp_client, void* buffer, int length);
typedef void (*tcp_close_cb)(TCPClient* tcp_client);


struct TCPClient
{
    int client_sock;
    const char* hostname;
    int port;
    
    tcp_connect_cb connect;
    tcp_send_cb send;
    tcp_receive_cb receive;
    tcp_close_cb close;
};





int TCPClient_Initialize(TCPClient** tcp_clientPtr, const char* hostname, int port);

int TCPClient_Connect(TCPClient* tcp_client);

int TCPClient_Read(TCPClient* tcp_client, void* buffer, int length);

int TCPClient_Write(TCPClient* tcp_client, const void* buffer, int length);

void TCPClient_Dispose(TCPClient** tcp_clientPtr);




#endif