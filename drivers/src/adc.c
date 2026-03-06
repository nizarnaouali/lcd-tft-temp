#include "stm32f429.h"
#include "adc.h"

void adc1_temp_sensor_init(void)
{
    ADC_CCR |= (1U << 23);     /* TSVREFE */
    ADC1_SMPR1 &= ~(7U << 18); /* SMP16 */
    ADC1_SMPR1 |=  (7U << 18); /* max sample */
    ADC1_SQR1 = 0U;
    ADC1_SQR3 = 16U;           /* channel 16 */
    ADC1_CR2 |= (1U << 0);     /* ADON */
}

uint16_t adc1_read_temp_raw(void)
{
    ADC1_CR2 |= (1U << 30); /* SWSTART */
    while ((ADC1_SR & (1U << 1)) == 0U) {
    }
    return (uint16_t)ADC1_DR;
}

float adc1_raw_to_celsius(uint16_t raw)
{
    const float vref = 3.3f;
    float vsense = ((float)raw / 4095.0f) * vref;
    return ((vsense - 0.76f) / 0.0025f) + 25.0f;
}
