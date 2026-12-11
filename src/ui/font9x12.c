/* Original UI+ glyphs and a reusable optional system text renderer. */
#include "ui/font9x12.h"
#include "driver/st7735s.h"
#include "app/monitor.h"
#include "ui/font9x12.inc"

uint8_t UI_PrintString9x12(const char *str, uint8_t x, uint8_t y, uint16_t fg, uint16_t bg)
{
	if (y + UI_FONT9X12_HEIGHT > LCD_HEIGHT)
		return x;
#if MON_ENABLE
	/* Clear the actual footprint before recording characters in the 6px text shadow. */
	unsigned count = 0;
	while (str[count] && x + (count + 1u) * UI_FONT9X12_WIDTH <= LCD_WIDTH)
		count++;
	if (count)
		MON_Clear(x, y, count * UI_FONT9X12_WIDTH, UI_FONT9X12_HEIGHT);
#endif
	while (*str && x + UI_FONT9X12_WIDTH <= LCD_WIDTH) {
		unsigned char c = (unsigned char)*str++;
		if (c >= 'a' && c <= 'z')
			c -= 'a' - 'A';
		if (c < 0x20 || c > 0x5f)
			c = '?';
#if MON_ENABLE
		MON_Char((char)c, x, y, 1);
#endif
		ST7735S_SetWindow(x, y, UI_FONT9X12_WIDTH, UI_FONT9X12_HEIGHT);
		for (unsigned row = 0; row < UI_FONT9X12_HEIGHT; row++)
			for (unsigned col = 0; col < UI_FONT9X12_WIDTH; col++)
				ST7735S_PushPixel(row < 11 && col < 8 && (font9x12[c - 0x20][row] & (0x80u >> col)) ? fg : bg);
		ST7735S_End();
		x += UI_FONT9X12_WIDTH;
	}
	return x;
}
