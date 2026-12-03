#pragma once

// uses PA1, PA2, PD0, ADC1, ADC2, T2, DMA1CH1

#include <debug.h>

typedef void (*sensor_callback_t)(float);

void sensor_init();

void sensor_start(sensor_callback_t);
void sensor_stop();

////////////////////////////////////////////////////////////////

void _sensor_irq(void); // for DMA1_Channel1
