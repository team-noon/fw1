#include <led.h>
#include <sensor.h>
#include <comms.h>

int main(void) {
  SystemCoreClockUpdate();
  Delay_Init();

  led_init();
  sensor_init();
  comms_init();

  sensor_start();

  u16 t = 0;
  while (1) {
    const float angle = sensor_angle();
    comms_stage(angle);

    if (t == 0) led_set(0, 0, 65535);
    else if (t == 300) led_set(0, 0, 0);
    
    t++;
    if (t >= 600) t = 0;
    
    Delay_Ms(1);
  }
}
