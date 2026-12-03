#include <comms.h>

struct {
  float value;
} _data_comms = {0};

void comms_init() {
  // init gpio
  RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOC | RCC_PB2Periph_AFIO, ENABLE);
  GPIO_PinRemapConfig(GPIO_PartialRemap3_USART1, ENABLE);

  GPIO_InitTypeDef GPIO_InitStructure = {0};
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOC, &GPIO_InitStructure);

  // init uart
  RCC_PB2PeriphClockCmd(RCC_PB2Periph_USART1, ENABLE);

  USART_InitTypeDef USART_InitStructure = {0};

  USART_InitStructure.USART_BaudRate = 115200;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl =
      USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Tx;

  USART_Init(USART1, &USART_InitStructure);

  USART_Cmd(USART1, ENABLE);
  USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);

  // init dma
  RCC_HBPeriphClockCmd(RCC_HBPeriph_DMA1, ENABLE);

  DMA_InitTypeDef DMA_InitStructure = {0};

  DMA_DeInit(DMA1_Channel4);
  DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)(&USART1->DATAR);
  DMA_InitStructure.DMA_MemoryBaseAddr = (u32)&_data_comms.value;
  DMA_InitStructure.DMA_BufferSize = 0;
  DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
  DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
  DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
  DMA_Init(DMA1_Channel4, &DMA_InitStructure);

  DMA_Cmd(DMA1_Channel4, DISABLE);
}

void comms_push(float value) {
  DMA_Cmd(DMA1_Channel4, DISABLE);

  // TODO check for TX done
  // TODO framing

  _data_comms.value = value;
  DMA_SetCurrDataCounter(DMA1_Channel4, 4);

  DMA_Cmd(DMA1_Channel4, ENABLE);
}
