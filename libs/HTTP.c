#include "HTTP.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>


void HTTPClient_Dispose(HTTPClient** http_clientPtr);


int HTTPClient_Initialize(HTTPClient** http_clientPtr, HTTP_Method method, const char* hostname, int port)
{
    HTTPClient* client = (HTTPClient*)malloc(sizeof(HTTPClient));

    if(client == NULL)
    {
        return -1; 
    }

    //tcp_client gets malloced inside TCPClient_Initialize, needs to be freed later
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
    const char* http_request = "POST /post HTTP/1.1\r\n""Host: %s\r\n""Content-Type: application/json\r\n""Content-Length: %d\r\n""\r\n""%s";
    const char* post_data = "{\"UUID\": \"1234\", \"Temperature\": \"20.2\", \"Timestamp\": \"999999\"}";

    char request_buffer[1024];
    int content_length = strlen(post_data);

    // Create the full HTTP POST request, post_data is added at the end
    int request_length = snprintf(request_buffer, sizeof(request_buffer), http_request, http_client->tcp_client->hostname, content_length, post_data);
    int bytes_sent = http_client->tcp_client->send(http_client->tcp_client, request_buffer, request_length);
    
    if(bytes_sent < 0)
    {
        return -1; 
    }


    
    char response_buffer[1024];
    int bytes_received = http_client->tcp_client->receive(http_client->tcp_client, response_buffer, sizeof(response_buffer) - 1);
    if (bytes_received < 0)
    {
        return -1; 
    }
    response_buffer[bytes_received] = '\0';
    printf("Response:\n%s\n", response_buffer);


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
            //removes task to exit main loop and then disposes http client
            //otherwise risk for accessing freed memory
            smw_destroy_task(http_client->task);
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

    tcp_client->close(&tcp_client);
    tcp_client = NULL;
    free(http_client);

    
}