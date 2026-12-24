#ifndef ADC_READER_H
#define ADC_READER_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"

#define ADC_READER_CHANNEL_COUNT  (2U)     /* PA0 = POT, PA1 = LDR */
#define ADC_READER_SAMPLES        (16U)    /* HALF BUF */
#define ADC_READER_ADC_MAX        (4095U)  /* 12 BIT */
#define ADC_READER_VREF_MV        (3300U)

typedef struct
{
  uint16_t raw;         /* AVG (16), 0..4095 */
  uint16_t millivolts;  /* mV 0..3300 */
} AdcReader_Value;

HAL_StatusTypeDef AdcReader_Start(void);
bool AdcReader_Process(void);
AdcReader_Value AdcReader_GetPot(void);
AdcReader_Value AdcReader_GetLdr(void);
bool AdcReader_HasError(void);

#endif
