#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>

void sensor_init(void);
void sensor_sample_and_cache(void);
float sensor_get_temp(void);
float sensor_get_hum(void);
float sensor_get_vib_rms(void);

#endif // SENSORS_H
