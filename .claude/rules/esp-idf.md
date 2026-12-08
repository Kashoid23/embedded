---
paths:
  - "**/src/*.c"
  - "**/main/*.c"
  - "**/platformio.ini"
---
# ESP32-S3 + ESP-IDF
- Перевіряй кожен esp_err_t (ESP_ERROR_CHECK або явна обробка).
- N16R8: GPIO35–37 зайняті Octal PSRAM — не використовувати.
- Задачі FreeRTOS: явно пояснюй розмір стеку і пріоритет.
- Без блокуючих циклів очікування; vTaskDelay лише в задачах, не в ISR.
