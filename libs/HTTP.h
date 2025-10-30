#ifndef HTTP_H
#define HTTP_H


#include "TCPClient.h"
#include "smw.h"

typedef enum {
    http_client_initialized = 0,
    http_client_connected = 1,
    http_client_POST = 2, 
    http_client_dispose = 7,
} HTTP_Status;

typedef enum{
    http_failed_to_connect = 1,
}HTTP_Error;

typedef enum{
    http_POST = 2,
}HTTP_Method;

typedef struct
{
    char* message;
}HTTP_Response;

typedef struct 
{
    smw_task* task;
    void (*callback)();
    HTTP_Status status;
    HTTP_Method method;
    TCPClient* tcp_client;
    HTTP_Response response;

}HTTPClient;

int HTTPClient_Initialize(HTTPClient** http_clientPtr, const char* hostname, int port, void (*callback)());

int HTTPClient_POST(HTTPClient* http_client, const char* resource, const char* body);

int HTTPClient_Work(HTTPClient* http_client);

void HTTPClient_Dispose(HTTPClient** http_clientPtr);


#endif