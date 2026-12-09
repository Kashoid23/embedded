#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "esp_err.h"

void UartLink_Init(void);
uint8_t UartLink_Receive(void);
esp_err_t UartLink_Send(void);

#endif /* UART_H */
