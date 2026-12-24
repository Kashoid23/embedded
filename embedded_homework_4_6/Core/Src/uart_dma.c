#include <string.h>
#include "uart_dma.h"
#include "main.h"

static uint8_t tx_buffer[UART_DMA_TX_BUFFER_SIZE];

static volatile bool tx_busy = false;

bool UartDma_IsBusy(void)
{
  return tx_busy;
}

HAL_StatusTypeDef UartDma_Send(const char *text)
{
  HAL_StatusTypeDef status;
  const size_t length = strlen(text);

  if (tx_busy)
  {
    status = HAL_BUSY;
  }
  else if ((length == 0U) || (length > UART_DMA_TX_BUFFER_SIZE))
  {
    status = HAL_ERROR;
  }
  else
  {
    (void)memcpy(tx_buffer, text, length);
    tx_busy = true;

    status = HAL_UART_Transmit_DMA(&huart1, tx_buffer, (uint16_t)length);

    if (status != HAL_OK)
    {
      tx_busy = false;
    }
  }

  return status;
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    tx_busy = false;
  }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    tx_busy = false;
  }
}
