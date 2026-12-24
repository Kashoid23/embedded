#ifndef UART_DMA_H
#define UART_DMA_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"

#define UART_DMA_TX_BUFFER_SIZE  (96U)

HAL_StatusTypeDef UartDma_Send(const char *text);
bool UartDma_IsBusy(void);

#endif
