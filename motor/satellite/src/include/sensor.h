#pragma once

#include <debug.h>

void sensor_init();

void sensor_start();
void sensor_stop();

float sensor_angle();

////////////////////////////////////////////////////////////////

void _sensor_irq(void); // for DMA1_Channel1
