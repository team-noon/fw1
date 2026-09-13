#pragma once

#include <debug.h>

void comms_init();
void comms_stage(float value);

////////////////////////////////////////////////////////////////

void _comms_irq(void); // for TIM2
