#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "button.h"

#define BTN_PIN      GPIO_NUM_0   // кнопка BOOT на платі (натиснута = 0)
#define DEBOUNCE_MS  50

static const char *TAG = "button";

static int        btn_last_state = 1;   // 1 = відпущена
static TickType_t btn_last_tick  = 0;

void Button_Init(void)
{
    gpio_reset_pin(BTN_PIN);
    gpio_set_direction(BTN_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BTN_PIN, GPIO_PULLUP_ONLY);
}

uint8_t Button_WasPressed(void)
{
    int        btn_state = gpio_get_level(BTN_PIN);
    TickType_t now       = xTaskGetTickCount();

    if (btn_state != btn_last_state && (now - btn_last_tick) >= pdMS_TO_TICKS(DEBOUNCE_MS))
    {
        btn_last_tick  = now;
        btn_last_state = btn_state;

        if (btn_state == 0)   // момент натискання
        {
            ESP_LOGI(TAG, "BOOT pressed");
            return 1;
        }
    }

    return 0;
}
