#ifndef __SSD1306_EXT_H__
#define __SSD1306_EXT_H__

#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <stdio.h>  // For snprintf
#include <stdarg.h> // For va_list, va_start, va_arg, va_end
#include <string.h> // For strlen, memcpy

#define SSD1306_DEFAULT_FONT Font_7x10
#define SSD1306_DEFAULT_COLOR White

// void ssd1306_PrintInt(int num, SSD1306_Font_t font, SSD1306_COLOR color);
void ssd1306_printf(const char* format, ...);

#endif /* __SSD1306_EXT_H__ */
