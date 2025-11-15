// firmware/src/main.c
#include <stdio.h>
#include <string.h>
#include <thread.h>
#include <xtimer.h>
#include <net/sock.h>
#include "sensors.h"
#include "edge_ai.h"
#include "network.h"
#include "ota.h"

#define STACKSIZE 4096
static char sensor_stack[THREAD_STACKSIZE_DEFAULT];
static char ai_stack[THREAD_STACKSIZE_DEFAULT];
static char net_stack[THREAD_STACKSIZE_DEFAULT];

void *sensor_thread(void *arg) {
    (void)arg;
    while (1) {
        sensor_sample_and_cache();
        xtimer_sleep(5); // sample every 5s (configurable)
    }
    return NULL;
}

void *ai_thread(void *arg) {
    (void)arg;
    while (1) {
        edge_infer_and_mark();
        xtimer_sleep(10); // run inference every 10s
    }
    return NULL;
}

void *network_thread(void *arg) {
    (void)arg;
    network_init();
    while (1) {
        network_publish_pending();
        ota_check_and_update();
        xtimer_sleep(2);
    }
    return NULL;
}

int main(void) {
    puts("[iot-edge-supervisor] starting...");

    thread_create(sensor_stack, sizeof(sensor_stack),  THREAD_PRIORITY_MAIN - 1, THREAD_CREATE_STACKTEST, sensor_thread, NULL, "sensors");
    thread_create(ai_stack,     sizeof(ai_stack),      THREAD_PRIORITY_MAIN - 2, THREAD_CREATE_STACKTEST, ai_thread, NULL, "edge-ai");
    thread_create(net_stack,    sizeof(net_stack),     THREAD_PRIORITY_MAIN - 3, THREAD_CREATE_STACKTEST, network_thread, NULL, "network");

    // main can sleep or run maintenance
    while (1) {
        xtimer_sleep(60);
    }
    return 0;
}
