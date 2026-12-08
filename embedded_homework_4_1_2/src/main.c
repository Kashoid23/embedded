#include "esp_log.h"
#include "uart.h"
#include "button.h"
#include "led.h"

static const char *TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "start");

    UartLink_Init();
    Led_Init();
    Button_Init();

    ESP_LOGI(TAG, "init done, loop start");

    while (1)
    {
        // STM32 > ESP32 (UartLink_Receive чекає до 10 мс — це й пауза циклу)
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
