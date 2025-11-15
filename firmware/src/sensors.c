#include "sensors.h"
#include <stdio.h>
#include <time.h>

// Implementação de exemplo — substitua por drivers reais (I2C/SPI/ADC)
static float last_temp = 25.0f;
static float last_hum = 50.0f;
static float last_vib = 0.001f;

void sensor_init(void) {
    // inicializar I2C, ADC, GPIOs
    puts("sensors: init");
}

void sensor_sample_and_cache(void) {
    // TODO: ler hardware
    // Simulação
    last_temp += 0.1f;
    last_hum += 0.05f;
    last_vib = (last_vib + 0.0005f);
}

float sensor_get_temp(void) { return last_temp; }
float sensor_get_hum(void)  { return last_hum; }
float sensor_get_vib_rms(void) { return last_vib; }
