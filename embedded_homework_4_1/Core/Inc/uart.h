#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "main.h"

void Uart_Init(UART_HandleTypeDef *huart);
uint8_t Uart_Receive(UART_HandleTypeDef *huart);
HAL_StatusTypeDef Uart_Send(UART_HandleTypeDef *huart);

#endif /* UART_H */
