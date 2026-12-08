#include "uart.h"
#include "main.h"

#define CMD_TOGGLE_LED 0x01

static volatile uint8_t rx_flag = 0;
static UART_HandleTypeDef *volatile rx_huart;
static uint8_t rx_byte;
static uint8_t tx_byte = CMD_TOGGLE_LED;

void Uart_Init(UART_HandleTypeDef *huart)
{
    if (HAL_UART_Receive_IT(huart, &rx_byte, 1) != HAL_OK)
    {
        Error_Handler();
    }
}

uint8_t Uart_Receive(UART_HandleTypeDef *huart)
{
    uint8_t result = 0;

    if (rx_flag == 1 && rx_huart == huart)
    {
        rx_flag = 0;

        if (rx_byte == CMD_TOGGLE_LED)
        {
            result = 1;
        }

        HAL_UART_Receive_IT(huart, &rx_byte, 1);
    }

    return result;
}

HAL_StatusTypeDef Uart_Send(UART_HandleTypeDef *huart)
{
    return HAL_UART_Transmit(huart, &tx_byte, 1, 10);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    rx_huart = huart;
    rx_flag = 1;
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    HAL_UART_Receive_IT(huart, &rx_byte, 1);
}
