#include "led.h"
#include "main.h"

void Led_Toggle(void)
{
	HAL_GPIO_TogglePin(LAB_LED_GPIO_Port, LAB_LED_Pin);
}
