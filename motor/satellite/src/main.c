#include <comms.h>
#include <led.h>
#include <sensor.h>

#include <math.h>

void angle_cb(float);

#define BUFFER_SIZE 16

float buffer[BUFFER_SIZE] = {0};
u8 cursor = 0;
float angle = 0;

int main(void) {
  SystemCoreClockUpdate();
  Delay_Init();

  led_init();
  led_set(65535, 0, 65535);

  Delay_Ms(1000);

  comms_init();
  sensor_init();

  sensor_start(angle_cb);

  // TODO safety checks & watchdog

  while (1)
    ;
}

u8 startup = 0;

void angle_cb(float raw) {
  buffer[cursor] = raw, cursor++;
  if (cursor >= BUFFER_SIZE)
    cursor = 0;

  if (startup < BUFFER_SIZE) {
    startup++;
    return;
  }

  float sum = 0;
  for (int i = 0; i < BUFFER_SIZE; i++)
    sum += buffer[i];
  float angle = sum / BUFFER_SIZE;

  comms_push(angle);
  led_set(0, 0, 65535 * (angle / (2 * M_PI)));
}
