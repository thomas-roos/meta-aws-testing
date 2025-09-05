#include <ggl/buffer.h>
#include <ggl/error.h>
#include <ggl/ipc/client.h>
#include <ggl/sdk.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>

static volatile bool running = true;
static int total_operations = 0;
static int successful_operations = 0;
static int failed_operations = 0;
static pthread_mutex_t stats_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int thread_id;
    int ops_per_second;
} thread_data_t;

static void update_stats(bool success) {
    pthread_mutex_lock(&stats_mutex);
    total_operations++;
    if (success) {
        successful_operations++;
    } else {
        failed_operations++;
    }
    pthread_mutex_unlock(&stats_mutex);
}

static void* stress_worker(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    char topic[64];
    char payload[256];
    
    snprintf(topic, sizeof(topic), "stress/test/thread%d", data->thread_id);
    
    while (running) {
        snprintf(payload, sizeof(payload), 
                "{\"thread\":%d,\"timestamp\":%ld,\"counter\":%d}", 
                data->thread_id, time(NULL), total_operations);
        
        GglError ret = ggipc_publish_to_iot_core(
            (GglBuffer){.data = (uint8_t*)topic, .len = strlen(topic)},
            (GglBuffer){.data = (uint8_t*)payload, .len = strlen(payload)},
            0
        );
        
        update_stats(ret == GGL_ERR_OK);
        
        usleep(1000000 / data->ops_per_second);
    }
    
    return NULL;
}

int main() {
    ggl_sdk_init();
    
    GglError ret = ggipc_connect();
    if (ret != GGL_ERR_OK) {
        exit(1);
    }
    
    int ops_per_second = 100;
    int num_threads = 5;
    
    pthread_t threads[num_threads];
    thread_data_t thread_data[num_threads];
    
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].ops_per_second = ops_per_second;
        pthread_create(&threads[i], NULL, stress_worker, &thread_data[i]);
    }
    
    // Print summary every minute continuously
    while (1) {
        sleep(60);
        pthread_mutex_lock(&stats_mutex);
        printf("IPC Stress: Total: %d, Success: %d, Failed: %d, Rate: %.1f%%\n", 
               total_operations, successful_operations, failed_operations,
               total_operations > 0 ? (successful_operations * 100.0) / total_operations : 0.0);
        pthread_mutex_unlock(&stats_mutex);
    }
    
    return 0;
}
