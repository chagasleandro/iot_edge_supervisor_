#include "network.h"
#include "sensors.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

void network_init(void) {
    puts("network: init (connect wifi, setup mqtt)");
    // inicializar Wi-Fi, MQTT client (RIOT fornece módulos de rede)
}

void network_publish_pending(void) {
    // construir payload JSON/CBOR e publicar em topics
    char buf[256];
    float t = sensor_get_temp();
    float h = sensor_get_hum();
    float v = sensor_get_vib_rms();

    int n = snprintf(buf, sizeof(buf), "{\"device_id\":\"esp32-01\",\"ts\":%ld,\"sensors\":{\"temp\":%.2f,\"hum\":%.2f,\"vib_rms\":%.5f}}", (long)time(NULL), t, h, v);
    if (n>0) {
        // publicar via MQTT
        puts("network: publishing payload: ");
        puts(buf);
    }
}

void ota_check_and_update(void) {
    // verificação simplificada — placeholder
}
