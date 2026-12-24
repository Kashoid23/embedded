#include "adc_reader.h"
#include "main.h"

#define ADC_READER_HALF_LENGTH    (ADC_READER_SAMPLES * ADC_READER_CHANNEL_COUNT)  /* 32 */
#define ADC_READER_BUFFER_LENGTH  (2U * ADC_READER_HALF_LENGTH)                    /* 64 */

static uint16_t dma_buffer[ADC_READER_BUFFER_LENGTH];

/* Прапорці з переривань DMA → volatile */
static volatile bool first_half_ready = false;   /* 0..31 */
static volatile bool second_half_ready = false;  /* 32..63 */
static volatile bool adc_error = false;

static AdcReader_Value pot = { 0U, 0U };
static AdcReader_Value ldr = { 0U, 0U };

static uint16_t RawToMillivolts(uint32_t raw)
{
  return (uint16_t)((raw * ADC_READER_VREF_MV) / ADC_READER_ADC_MAX);
}

static void AverageHalf(uint32_t first_index)
{
  uint32_t pot_sum = 0U;
  uint32_t ldr_sum = 0U;
  uint32_t i;

  for (i = 0U; i < ADC_READER_SAMPLES; i++)
  {
    const uint32_t index = first_index + (i * ADC_READER_CHANNEL_COUNT);

    pot_sum += dma_buffer[index];        /* PA0 (Rank 1) */
    ldr_sum += dma_buffer[index + 1U];   /* PA1 (Rank 2) */
  }

  pot.raw = (uint16_t)(pot_sum / ADC_READER_SAMPLES);
  ldr.raw = (uint16_t)(ldr_sum / ADC_READER_SAMPLES);
  pot.millivolts = RawToMillivolts(pot.raw);
  ldr.millivolts = RawToMillivolts(ldr.raw);
}

HAL_StatusTypeDef AdcReader_Start(void)
{
  HAL_StatusTypeDef status;

  status = HAL_ADC_Start_DMA(&hadc1, (uint32_t *)dma_buffer, ADC_READER_BUFFER_LENGTH);

  if (status == HAL_OK)
  {
    status = HAL_TIM_Base_Start(&htim2);
  }

  return status;
}

bool AdcReader_Process(void)
{
  bool is_updated = false;

  if (first_half_ready)
  {
    first_half_ready = false;
    AverageHalf(0U);
    is_updated = true;
  }

  if (second_half_ready)
  {
    second_half_ready = false;
    AverageHalf(ADC_READER_HALF_LENGTH);
    is_updated = true;
  }

  return is_updated;
}

AdcReader_Value AdcReader_GetPot(void)
{
  return pot;
}

AdcReader_Value AdcReader_GetLdr(void)
{
  return ldr;
}

bool AdcReader_HasError(void)
{
  return adc_error;
}

void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc == &hadc1)
  {
    first_half_ready = true;
  }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc == &hadc1)
  {
    second_half_ready = true;
  }
}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc == &hadc1)
  {
    adc_error = true;
  }
}
