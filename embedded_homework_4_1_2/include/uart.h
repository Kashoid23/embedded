#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "esp_err.h"

// Префікс UartLink_, бо в ROM ESP32 вже є функція Uart_Init
void      UartLink_Init(void);
uint8_t   UartLink_Receive(void);   // чекає байт до 10 мс; 1 = прийшла команда "перемкни LED"
esp_err_t UartLink_Send(void);      // надіслати STM32 команду "перемкни LED"

#endif /* UART_H */
