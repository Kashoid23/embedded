#include "esp_log.h"
#include "uart.h"
#include "button.h"
#include "led.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "Start");

    UartLink_Init();
    Led_Init();
    Button_Init();

    ESP_LOGI(TAG, "Loop Start");

    while (1)
    {
        // STM32 > ESP32
        if (UartLink_Receive())
        {
            Led_Toggle();
        }

        // ESP32 > STM32
        if (Button_WasPressed())
        {
            UartLink_Send();
        }
    }
}
