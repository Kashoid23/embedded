#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_err.h"
#include "esp_log.h"
#include "uart.h"

#define CMD_TOGGLE_LED  0x01            // такий самий байт, як у STM32

#define LINK_UART       UART_NUM_1
#define LINK_TX_PIN     GPIO_NUM_17     // → PA3 (USART2_RX) STM32
#define LINK_RX_PIN     GPIO_NUM_18     // ← PA2 (USART2_TX) STM32
#define LINK_BAUD       115200          // має збігатися з USART2 у STM32
#define RX_BUF_SIZE     256             // має бути більшим за апаратний FIFO (128 байтів)
#define RX_WAIT_MS      10

static const char *TAG = "uart";
static const uint8_t tx_byte = CMD_TOGGLE_LED;

void UartLink_Init(void)
{
    const uart_config_t cfg = {
        .baud_rate  = LINK_BAUD,
        .data_bits  = UART_DATA_8_BITS,       // 8
        .parity     = UART_PARITY_DISABLE,    // N
        .stop_bits  = UART_STOP_BITS_1,       // 1   → 8N1, як у STM32
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(LINK_UART, RX_BUF_SIZE, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(LINK_UART, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(LINK_UART, LINK_TX_PIN, LINK_RX_PIN,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    ESP_LOGI(TAG, "UART%d ready: TX=GPIO%d RX=GPIO%d, %d baud",
             LINK_UART, LINK_TX_PIN, LINK_RX_PIN, LINK_BAUD);
}

uint8_t UartLink_Receive(void)
{
    uint8_t rx_byte;
    int len = uart_read_bytes(LINK_UART, &rx_byte, 1, pdMS_TO_TICKS(RX_WAIT_MS));

    if (len == 1)
    {
        ESP_LOGI(TAG, "rx 0x%02X", rx_byte);
    }

    if (len == 1 && rx_byte == CMD_TOGGLE_LED)
    {
        return 1;
    }

    return 0;
}

esp_err_t UartLink_Send(void)
{
    int written = uart_write_bytes(LINK_UART, &tx_byte, 1);   // кількість байтів або -1

    ESP_LOGI(TAG, "tx 0x%02X, written=%d", tx_byte, written);

    if (written == 1)
    {
        return ESP_OK;
    }

    return ESP_FAIL;
}
