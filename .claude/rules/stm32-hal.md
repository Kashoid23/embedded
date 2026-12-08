---
paths:
  - "**/Core/**/*.c"
  - "**/Core/**/*.h"
  - "**/*.ioc"
---
# STM32F411 + HAL
- Код лише між /* USER CODE BEGIN ... */ та /* USER CODE END ... */ — інше CubeMX перезапише.
- Black Pill: HSE 25 MHz, SYSCLK до 100 MHz, SYS → Debug: Serial Wire.
- Для таймерів завжди показуй формулу: f = f_TIM / ((PSC+1) * (ARR+1)).
- Перед вибором піна перевір альтернативну функцію і FT (5V-tolerant) у docs/DS_stm32f411ce.pdf.
- Пояснюй, що робить кожна HAL-функція, і що відбувається на рівні регістрів.
