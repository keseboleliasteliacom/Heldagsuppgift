#include "HTTP.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>


void HTTPClient_Dispose(HTTPClient** http_clientPtr);


int HTTPClient_Initialize(HTTPClient** http_clientPtr, HTTP_Method method, char* hostname, int port)
{
    HTTPClient* client = (HTTPClient*)malloc(sizeof(HTTPClient));

    if(client == NULL)
    {
        return -1; 
    }

    int result = TCPClient_Initialize(&((client)->tcp_client), hostname, port);

    if (result != 0)
    {
        free(client);
        return -1; 
    }


    client->task = smw_create_task(client, HTTPClient_Work); 
    client->status = http_client_initialized;
    client->method = method; 

    *http_clientPtr = client;
    return 0;
}

int HTTPClient_POST(HTTPClient* http_client)
{

    return 0;
}

void HTTPClient_Work(void* _Context)
{
    HTTPClient* http_client = (HTTPClient*)_Context;

    switch(http_client->status)
    {
        case http_client_initialized:
        {
            int result = http_client->tcp_client->connect(http_client->tcp_client);
            if (result != 0)
            {
                http_client->status = http_client_dispose;
                return http_failed_to_connect;
            }
            http_client->status = http_client_connected;
            break;
        }
        case http_client_connected:
        {
            if (http_client->method == http_POST)
            {
                http_client->status = http_client_POST;
            }
            break;
        }
        case http_client_POST:
        {
            HTTPClient_POST(http_client);
            http_client->status = http_client_dispose;
            break;
        }
        case http_client_dispose:
        {
            HTTPClient_Dispose(&http_client);
            break;
        }
        default:
            break;
    }

    return 0;
}

void HTTPClient_Dispose(HTTPClient** http_clientPtr)
{
    if(http_clientPtr == NULL || *http_clientPtr == NULL)
    {
        return;
    }

    HTTPClient* http_client = *http_clientPtr;
    TCPClient* tcp_client = http_client->tcp_client;

    smw_destroy_task(http_client->task);
    tcp_client->close(&tcp_client);
    tcp_client = NULL;
    free(http_client);

    
}