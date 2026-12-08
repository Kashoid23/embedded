#include <stdint.h>
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip.h"
#include "led.h"

#define LED_PIN 48
#define LED_BRIGHTNESS 20

static const char *TAG = "led";

static led_strip_handle_t led_strip;
static uint8_t led_state = 0;

void Led_Init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_PIN,
        .max_leds = 1,
        .led_model = LED_MODEL_WS2812,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    led_strip_clear(led_strip);

    ESP_LOGI(TAG, "RGB LED ready on GPIO%d", LED_PIN);
}

void Led_Toggle(void)
{
    led_state = !led_state;

    if (led_state)
    {
        led_strip_set_pixel(led_strip, 0, 0, LED_BRIGHTNESS, 0);
        led_strip_refresh(led_strip);
    }
    else
    {
        led_strip_clear(led_strip);
    }

    ESP_LOGI(TAG, "LED %s", led_state ? "ON" : "OFF");
}
