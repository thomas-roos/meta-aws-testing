#include <ggl/buffer.h>
#include <ggl/error.h>
#include <ggl/ipc/client.h>
#include <ggl/sdk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int main() {
    ggl_sdk_init();
    
    GglError ret = ggipc_connect();
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    int counter = 0;
    while (1) {
        char message[256];
        snprintf(message, sizeof(message), 
                "{\"sender\":\"IPCSender\",\"counter\":%d,\"timestamp\":%ld}", 
                counter++, time(NULL));
        
        ret = ggipc_publish_to_topic_binary(
            GGL_STR("local/messages"),
            (GglBuffer){.data = (uint8_t*)message, .len = strlen(message)}
        );
        
        sleep(1);  // Changed from 5 to 1 second
    }
    
    return 0;
}
