#ifndef HTTP_H
#define HTTP_H


#include "TCPClient.h"
#include "smw.h"

typedef enum {
    http_client_initialized = 0,
    http_client_connected = 1,
    http_client_POST = 2, 
    http_client_dispose = 3,
} HTTP_Status;

typedef enum{
    http_failed_to_connect = 1,
}HTTP_Error;

typedef enum{
    http_POST = 2,
}HTTP_Method;

typedef struct 
{
    smw_task* task;
    HTTP_Status status;
    HTTP_Method method;
    TCPClient* tcp_client;

}HTTPClient;

int HTTPClient_Initialize(HTTPClient** http_clientPtr, HTTP_Method method, const char* hostname, int port);

int HTTPClient_POST(HTTPClient* http_client);

void HTTPClient_Work(void* _Context);

void HTTPClient_Dispose(HTTPClient** http_clientPtr);


#endif