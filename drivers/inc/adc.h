#ifndef DRV_ADC_H
#define DRV_ADC_H

#include <stdint.h>

void adc1_temp_sensor_init(void);
uint16_t adc1_read_temp_raw(void);
int32_t adc1_raw_to_celsius_x10(uint16_t raw);

#endif
