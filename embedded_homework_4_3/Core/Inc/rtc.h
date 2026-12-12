#ifndef RTC_H
#define RTC_H

#include <stdint.h>

typedef struct
{
	uint8_t hour;
	uint8_t minute;
	uint8_t second;
	uint8_t day_of_week;
	uint8_t date;
	uint8_t month;
	uint16_t year;
} RTCDateTime;

void RTC_Init(void);
RTCDateTime RTC_Read(void);

#endif /* RTC_H */
