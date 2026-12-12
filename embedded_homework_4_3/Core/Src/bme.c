#include "bme.h"
#include "bme280/BME280_STM32.h"
#include <stdbool.h>

static BME280_Data_t BME280;
static bool bme_ready = false;

static void bme_check_status(void)
{
	uint8_t id = 0;
	bme_ready = (HAL_I2C_IsDeviceReady(&hi2c1, BME280_ADDR, 1, 100) == HAL_OK) && (HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, CHIP_ID_REG_ADDR, I2C_MEMADD_SIZE_8BIT, &id, 1, 100) == HAL_OK) && (id == CHIP_ID_BME);
}

void BME_Init(void)
{
	bme_check_status();

	if (bme_ready)
	{
		BME280_Init_t BME280_InitStruct = {0};

		Reset_BME280();

		BME280_InitStruct.Filter = FILTER_8;     				//FILTER_X
		BME280_InitStruct.Mode = BME280_NORMAL_MODE;		 	//SLEEP, NORMAL or FORCE can be written
		BME280_InitStruct.OverSampling_H = OVERSAMPLING_16;		//OVERSAMPLING_X
		BME280_InitStruct.OverSampling_P = OVERSAMPLING_16;		//OVERSAMPLING_X
		BME280_InitStruct.OverSampling_T = OVERSAMPLING_16;		//OVERSAMPLING_X
		BME280_InitStruct.SPI_EnOrDıs = SPI3_W_DISABLE;			//SPI3_W_DISABLE or SPI3_W_ENABLE can be written
		BME280_InitStruct.T_StandBy = T_SB_250;					//T_SB_X

		BME280Init(BME280_InitStruct);
	}
}

uint32_t BME_Read(void)
{
	if (bme_ready)
	{
		BME280Calculation(&BME280);

		return (uint32_t)(BME280.Temperature * 10.0f);
	}

	return BME_NO_DATA;
}
