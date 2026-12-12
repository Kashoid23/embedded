#include "rtc.h"
#include "main.h"
#include "ds1307/ds1307_for_stm32_hal.h"
#include <stdbool.h>

#define RTC_RESET_DATETIME 0 // 1 to reset date and time

extern I2C_HandleTypeDef hi2c1;

static bool rtc_ready = false;

static void rtc_check_status(void)
{
	rtc_ready = (HAL_I2C_IsDeviceReady(&hi2c1, DS1307_I2C_ADDR << 1, 1, 100) == HAL_OK);
}

static void rtc_reset(void)
{
	DS1307_SetDayOfWeek(6); // 0=Sun...6=Sat
	DS1307_SetDate(12);
	DS1307_SetMonth(12);
	DS1307_SetYear(2026);
	DS1307_SetHour(8); // 24
	DS1307_SetMinute(21);
	DS1307_SetSecond(0);
}

void RTC_Init(void)
{
	rtc_check_status();

	if (rtc_ready)
	{
		DS1307_Init(&hi2c1);
#if RTC_RESET_DATETIME
	rtc_reset();
#endif
	}
}

RTCDateTime RTC_Read(void)
{
	RTCDateTime date_time = {0};

	if (rtc_ready)
	{
		date_time.second = DS1307_GetSecond();
		date_time.minute = DS1307_GetMinute();
		date_time.hour = DS1307_GetHour();
		date_time.day_of_week = DS1307_GetDayOfWeek();
		date_time.date = DS1307_GetDate();
		date_time.month = DS1307_GetMonth();
		date_time.year = DS1307_GetYear();
	}

	return date_time;
}
