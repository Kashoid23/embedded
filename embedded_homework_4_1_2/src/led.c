#include <stdint.h>
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip.h"
#include "led.h"

#define LED_PIN         48    // вбудований RGB WS2812 (на DevKitC v1.1 — 38)
#define LED_BRIGHTNESS  20    // 0..255; 255 сліпить

static const char *TAG = "led";

static led_strip_handle_t led_strip;   // "ручка" світлодіода, як huart у HAL
static uint8_t led_state = 0;

void Led_Init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_PIN,
        .max_leds       = 1,                  // на платі один світлодіод
        .led_model      = LED_MODEL_WS2812,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000,    // 10 МГц: крок імпульсів 0.1 мкс
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    led_strip_clear(led_strip);               // на старті вимкнений

    ESP_LOGI(TAG, "RGB LED ready on GPIO%d", LED_PIN);
}

void Led_Toggle(void)
{
    led_state = !led_state;

    if (led_state)
    {
        led_strip_set_pixel(led_strip, 0, 0, LED_BRIGHTNESS, 0);   // R=0, G=20, B=0 — зелений
        led_strip_refresh(led_strip);                              // відправити колір у світлодіод
    }
    else
    {
        led_strip_clear(led_strip);                                // вимкнути
    }

    ESP_LOGI(TAG, "LED %s", led_state ? "ON" : "OFF");
}
