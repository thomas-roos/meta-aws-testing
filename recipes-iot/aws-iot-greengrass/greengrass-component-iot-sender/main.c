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
                "{\"sender\":\"IoTSender\",\"counter\":%d,\"timestamp\":%ld}", 
                counter++, time(NULL));
        
        ret = ggipc_publish_to_iot_core(
            GGL_STR("iot/messages"),
            (GglBuffer){.data = (uint8_t*)message, .len = strlen(message)},
            0
        );
        
        sleep(2);
    }
    
    return 0;
}
