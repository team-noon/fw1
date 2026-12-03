#pragma once

// uses PC3, T1CH3, DMA1CH5
// TODO no DMA

#include <debug.h>

void led_init();
void led_set(u16 r, u16 g, u16 b);

////////////////////////////////////////////////////////////////

void _led_irq(void); // for DMA1_Channel5
