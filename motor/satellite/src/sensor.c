#include <sensor.h>
#include <util.h>

#include <math.h>

// pin X: PA2, A0
// pin Y: PA1, A1
// sleep pin: PD0

#define ADC_MIDPOINT 2048.0f
#define STARTUP_SAMPLES 5

struct {
  u16 A[2];
  u8 start_samples;
  volatile float angle;
} _data_sensor = {0};

void sensor_init() {
  // init GPIO
  GPIO_InitTypeDef GPIO_InitStructure = {0};
  RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA | RCC_PB2Periph_GPIOD, ENABLE);
  
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0; // sleep
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
  GPIO_Init(GPIOD, &GPIO_InitStructure);
  GPIO_WriteBit(GPIOD, GPIO_Pin_0, Bit_SET); // put to sleep
  
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; // PX
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; // PY
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  // init DMA
  DMA_InitTypeDef DMA_InitStructure = {0};

  RCC_HBPeriphClockCmd(RCC_HBPeriph_DMA1, ENABLE);

  DMA_DeInit(DMA1_Channel1);
  DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&ADC1->RDATAR;
  DMA_InitStructure.DMA_MemoryBaseAddr = (u32)_data_sensor.A;
  DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
  DMA_InitStructure.DMA_BufferSize = 2;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
  DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
  DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
  DMA_Init(DMA1_Channel1, &DMA_InitStructure);

  // config DMA IRQ
  NVIC_InitTypeDef NVIC_InitStructure = {0};

  NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel1_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);

  DMA_ITConfig(DMA1_Channel1, DMA_IT_TC, ENABLE);
  DMA_Cmd(DMA1_Channel1, ENABLE);

  // init ADC
  ADC_InitTypeDef  ADC_InitStructure = {0};
  RCC_PB2PeriphClockCmd(RCC_PB2Periph_ADC1, ENABLE);
  RCC_ADCCLKConfig(RCC_PCLK2_Div8);

  ADC_DeInit(ADC1);
  ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
  ADC_InitStructure.ADC_ScanConvMode = ENABLE;
  ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
  ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T2_TRGO;
  ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
  ADC_InitStructure.ADC_NbrOfChannel = 2;
  ADC_Init(ADC1, &ADC_InitStructure);

  ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_CyclesMode3);
  ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_CyclesMode3);

  ADC_ExternalTrigConvCmd(ADC1, ENABLE);

  ADC_DMACmd(ADC1, DISABLE);
  ADC_Cmd(ADC1, DISABLE);

  ADC_BufferCmd(ADC1, DISABLE);

  // init TIM
  RCC_PB1PeriphClockCmd(RCC_PB1Periph_TIM2, ENABLE);

  TIM_CounterModeConfig(TIM2, TIM_CounterMode_Up);
  TIM_SelectOutputTrigger(TIM2, TIM_TRGOSource_Update);
  TIM_PrescalerConfig(TIM2, 48 - 1, TIM_PSCReloadMode_Immediate);
  TIM_SetAutoreload(TIM2, 1000 - 1);

  TIM_Cmd(TIM2, ENABLE); // note: shared resource
}

void sensor_start() {
  DMA_ClearITPendingBit(DMA1_IT_TC1);

  GPIO_WriteBit(GPIOD, GPIO_Pin_0, Bit_RESET); // exit from sleep

  _data_sensor.start_samples = 0;
  
  ADC_DMACmd(ADC1, ENABLE);
  ADC_Cmd(ADC1, ENABLE);
  
  // TIM_Cmd(TIM2, ENABLE); // note: shared resource
}

void sensor_stop() {
  wait(!DMA_GetITStatus(DMA1_IT_TC1), 2);
  
  ADC_DMACmd(ADC1, DISABLE);
  ADC_Cmd(ADC1, DISABLE);
  
  // TIM_Cmd(TIM2, DISABLE); // note: shared resource
  GPIO_WriteBit(GPIOD, GPIO_Pin_0, Bit_SET); // put to sleep
}

float sensor_angle() {
  return _data_sensor.angle;
}

void _sensor_irq(void) {
  if (DMA_GetITStatus(DMA1_IT_TC1)) {
    if (_data_sensor.start_samples < STARTUP_SAMPLES)
      _data_sensor.start_samples++;
    else {
      uint16_t px = _data_sensor.A[0];
      uint16_t py = _data_sensor.A[1];

      float x = (float)px - 2446.0f;
      float y = (float)py - 2157.0f;

      float angle = atan2f(y, x);

      if (angle < 0.0f)
          angle += 2.0f * M_PI;
      _data_sensor.angle = angle;
    }
    
    DMA_ClearITPendingBit(DMA1_IT_TC1);
  }
}
