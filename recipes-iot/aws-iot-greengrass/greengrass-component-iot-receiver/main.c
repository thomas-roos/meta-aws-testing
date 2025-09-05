#include <ggl/buffer.h>
#include <ggl/error.h>
#include <ggl/ipc/client.h>
#include <ggl/sdk.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void message_handler(GglBuffer topic, GglBuffer payload) {
    printf("IoT Received: %.*s\n", (int)payload.len, payload.data);
}

int main() {
    ggl_sdk_init();
    
    GglError ret = ggipc_connect();
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    ret = ggipc_subscribe_to_iot_core(GGL_STR("iot/messages"), 0, &message_handler);
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    while (1) {
        sleep(1);
    }
    
    return 0;
}
