#include "button.h"
#include "main.h"

#define DEBOUNCE_MS 50

static GPIO_PinState btn_last_state	= GPIO_PIN_SET;
static uint32_t btn_last_ms = 0;

uint8_t Button_WasPressed(void)
{
	GPIO_PinState btn_state = HAL_GPIO_ReadPin(LAB_BUTTON_GPIO_Port, LAB_BUTTON_Pin);
    uint32_t now = HAL_GetTick();

    if (btn_state != btn_last_state && (now - btn_last_ms) >= DEBOUNCE_MS)
    {
        btn_last_ms = now;
        btn_last_state = btn_state;

        if (btn_state == GPIO_PIN_RESET)
        {
            return 1;
        }
    }

    return 0;
}
