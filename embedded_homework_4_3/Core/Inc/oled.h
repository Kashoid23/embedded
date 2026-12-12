#ifndef OLED_H
#define OLED_H

#include "rtc.h"

void OLED_Init(void);
void OLED_Update(RTCDateTime date_time, uint32_t temperature);

#endif /* OLED_H */
