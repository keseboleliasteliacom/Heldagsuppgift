#include "libs/smw.h"
#include "libs/HTTP.h"
#include <stdio.h>



int main()
{
    smw_init();
    HTTPClient* http_client = NULL;
    HTTPClient_Initialize(&http_client, http_POST, "httpbin.org", 80);

    while(smw_getTaskCount() > 0)
    {
        smw_work(5000);
    }
    HTTPClient_Dispose(&http_client);
    smw_dispose();
    return 0;
}