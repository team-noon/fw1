#pragma once

// uses PC0, U1TX3, DMA1CH4
// TODO half-duplex

#include <debug.h>

void comms_init();
void comms_stage(float);
