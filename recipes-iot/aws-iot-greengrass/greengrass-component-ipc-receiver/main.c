#include <ggl/buffer.h>
#include <ggl/error.h>
#include <ggl/ipc/client.h>
#include <ggl/sdk.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void binary_handler(GglBuffer topic, GglBuffer payload) {
    // Silent operation - no logging
}

int main() {
    ggl_sdk_init();
    
    GglError ret = ggipc_connect();
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    GgIpcSubscribeToTopicCallbacks callbacks = {
        .binary_handler = binary_handler,
        .json_handler = NULL
    };
    
    ret = ggipc_subscribe_to_topic(GGL_STR("local/messages"), &callbacks);
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    while (1) {
        sleep(1);
    }
    
    return 0;
}
