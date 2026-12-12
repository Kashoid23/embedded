#include "oled.h"
#include "ssd1306/ssd1306.h"
#include "ssd1306/ssd1306_fonts.h"
#include "rtc.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

static const char *DAY_NAMES[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

void OLED_Init(void)
{
	ssd1306_Init();
}

static void draw_date(RTCDateTime date_time)
{
	char buf[20];
	// Sat 14.02.2026
	snprintf(buf, sizeof(buf), "%s %02u.%02u.%04u", DAY_NAMES[date_time.day_of_week % 7], date_time.date, date_time.month, date_time.year);
	// (128 - 14*7) / 2 = 15
	ssd1306_SetCursor(0, 0);
	ssd1306_WriteString(buf, Font_7x10, White);
}


static void draw_time(RTCDateTime date_time)
{
    char buf[8];

    // HH:MM
    snprintf(buf, sizeof(buf), "%02u:%02u", date_time.hour, date_time.minute);
    ssd1306_SetCursor(0, 15);
    ssd1306_WriteString(buf, Font_16x26, White);

    // SS
    snprintf(buf, sizeof(buf), ":%02u", date_time.second);
    ssd1306_SetCursor(84, 21);
    ssd1306_WriteString(buf, Font_11x18, White);
}

static void draw_temperature(uint32_t temperature)
{
    char buf[12];

	bool negative = temperature < 0;
	if (negative) {
		temperature = -temperature;
	}
	snprintf(buf, sizeof(buf), "%s%ld.%ld", negative ? "-" : "", (long)(temperature / 10), (long)(temperature % 10));

    uint8_t x = 0;
    uint8_t width = (uint8_t)(strlen(buf) * 7);
    ssd1306_SetCursor(x, 42);
    ssd1306_WriteString(buf, Font_7x10, White);
    ssd1306_DrawCircle(x + width + 2, 43, 1, White); // С
    ssd1306_SetCursor(x + width + 5, 42);
    ssd1306_WriteString("C", Font_7x10, White);
}

static void draw_progress(RTCDateTime date_time)
{
	ssd1306_DrawRectangle(0, 55, 127, 63, White);
	uint8_t fill = (uint8_t)(date_time.second * 123 / 59);
	if (fill > 0) {
		ssd1306_FillRectangle(2, 57, 2 + fill, 61, White);
	}
}

// Sat 14.02.2026          		 ← Font_7x10
// ██████ : ██████ :59           ← HH:MM 16x26 жирним, :SS Font_11x18
// 25.0°C                        ← температура
// [████████████████████████]    ← прогресбар секунд

void OLED_Update(RTCDateTime date_time, uint32_t temperature)
{
	ssd1306_Fill(Black);
	draw_date(date_time);
	draw_time(date_time);
	draw_temperature(temperature);
	draw_progress(date_time);
	ssd1306_UpdateScreen();
}
