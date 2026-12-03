#pragma once

#include <debug.h>

#define wait(condition, timeoutMillis)                                         \
  for (u8 _i = 0; _i < (timeoutMillis) && (condition); _i++) {                 \
    Delay_Ms(1);                                                               \
  }
