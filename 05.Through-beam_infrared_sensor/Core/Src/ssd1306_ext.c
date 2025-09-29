#include "ssd1306_ext.h"

// void ssd1306_PrintInt(int num, SSD1306_Font_t font, SSD1306_COLOR color)
// {
//     char buffer[16] = {0};
//     sprintf(buffer, "%d", num);
//     ssd1306_WriteString(buffer, font, color);
//     ssd1306_UpdateScreen();
// }

// // [2025-06-21] Note: Code blocks and their comments must be in English.

// /**
//  * @brief Converts an unsigned integer to a string in a specified base.
//  * @param value The unsigned integer to convert.
//  * @param buffer The buffer to store the resulting string.
//  * @param base The base of conversion (10 for decimal, 16 for hex, 2 for binary).
//  * @return char* A pointer to the resulting string.
//  */
// static char* uitoa_base(uint32_t value, char* buffer, int base) {
//     char *ptr = buffer;
//     char *ptr1 = buffer;
//     char temp_char;
//     uint32_t temp_value;

//     // A special case for 0
//     if (value == 0) {
//         *ptr++ = '0';
//         *ptr = '\0';
//         return buffer;
//     }

//     // Process individual digits
//     while (value > 0) {
//         temp_value = value;
//         value /= base;
//         temp_char = temp_value - value * base;
        
//         // Convert to ASCII char
//         if (temp_char < 10) {
//             *ptr++ = temp_char + '0';
//         } else {
//             // For hexadecimal (A-F)
//             *ptr++ = temp_char - 10 + 'A';
//         }
//     }

//     // Append base prefix for non-decimal numbers (optional)
//     if (base == 16) {
//         *ptr++ = 'x';
//         *ptr++ = '0';
//     } else if (base == 2) {
//         *ptr++ = 'b';
//         *ptr++ = '0';
//     }

//     *ptr = '\0';

//     // Reverse the string
//     ptr--;
//     while(ptr1 < ptr) {
//         temp_char = *ptr;
//         *ptr-- = *ptr1;
//         *ptr1++ = temp_char;
//     }

//     return buffer;
// }

// NOTE: You must define a default font and color in ssd1306.h (or elsewhere)
// For example:
// extern SSD1306_Font_t Font_7x10;
// #define SSD1306_DEFAULT_FONT Font_7x10
// #define SSD1306_DEFAULT_COLOR White

// -----------------------------------------------------------------------------
// Helper function to convert a value to a binary string
// -----------------------------------------------------------------------------
// Helper function to convert a value to a binary string.
// 'buffer' must be large enough (e.g., 33 for a 32-bit number + '\0').
static char* ssd1306_itobin(uint32_t val, char* buffer, int bits) {
    if (bits > 32 || bits <= 0) return buffer; // Safety check
    
    // Start from the end of the buffer (including null terminator)
    int i = bits;
    buffer[i--] = '\0';
    
    // Fill the buffer from right to left
    for (; i >= 0; i--) {
        buffer[i] = (val & 1) ? '1' : '0';
        val >>= 1;
    }
    
    return buffer;
}


// -----------------------------------------------------------------------------
// Simplified printf-like function for SSD1306
// -----------------------------------------------------------------------------
/**
 * @brief Prints a formatted string to the SSD1306 display at the current cursor position.
 * Supports standard format specifiers (%d, %s, %c, %f, %x, %X) 
 * and adds support for a custom binary specifier (%b).
 * * @param format The format string (similar to printf).
 * @param ... Variable arguments based on the format string.
 */
void ssd1306_printf(const char* format, ...) {
    // 1. Get default settings (assuming they are defined in ssd1306.h)
    SSD1306_Font_t Font = SSD1306_DEFAULT_FONT;
    SSD1306_COLOR color = SSD1306_DEFAULT_COLOR;
    
    // 2. Local buffer for string manipulation. 
    //    A size of 128 is usually enough for a line or two.
    char temp_buffer[128]; 
    char* str_ptr = NULL;
    
    va_list args;
    va_start(args, format);
    
    const char* ptr = format;
    while (*ptr) {
        if (*ptr == '%') {
            ptr++; // Move past '%'
            switch (*ptr) {
                // --- Standard Specifiers (Simplified) ---
                case 'c': {
                    char c = (char)va_arg(args, int);
                    ssd1306_WriteChar(c, Font, color);
                    break;
                }
                case 's': {
                    str_ptr = va_arg(args, char*);
                    ssd1306_WriteString(str_ptr, Font, color);
                    break;
                }
                case 'd': // Decimal integer
                case 'i': {
                    int val = va_arg(args, int);
                    snprintf(temp_buffer, sizeof(temp_buffer), "%d", val);
                    ssd1306_WriteString(temp_buffer, Font, color);
                    break;
                }
                // --- Hexadecimal Specifiers (Your request) ---
                case 'x': 
                case 'X': {
                    unsigned int val = va_arg(args, unsigned int);
                    snprintf(temp_buffer, sizeof(temp_buffer), (*ptr == 'x' ? "%x" : "%X"), val);
                    ssd1306_WriteString(temp_buffer, Font, color);
                    break;
                }
                // --- Floating Point (Optional, requires snprintf float support) ---
                case 'f': {
                    // Note: Floating point support in snprintf might need a special linker flag in embedded systems!
                    double val = va_arg(args, double);
                    snprintf(temp_buffer, sizeof(temp_buffer), "%.2f", val); // Format to 2 decimal places
                    ssd1306_WriteString(temp_buffer, Font, color);
                    break;
                }
                // --- Custom Binary Specifier (Your request) ---
                case 'b': {
                    // NOTE: This assumes 32-bit integers. Adjust '33' for different sizes.
                    uint32_t val = va_arg(args, uint32_t);
                    char binary_buffer[33]; // Max 32 bits + '\0'
                    ssd1306_itobin(val, binary_buffer, 32); 
                    ssd1306_WriteString(binary_buffer, Font, color);
                    break;
                }
                // --- Percentage sign ---
                case '%': {
                    ssd1306_WriteChar('%', Font, color);
                    break;
                }
                default:
                    // If an unknown specifier is encountered, print the % and the character
                    ssd1306_WriteChar('%', Font, color);
                    ssd1306_WriteChar(*ptr, Font, color);
                    break;
            }
        } else {
            // Print regular characters
            ssd1306_WriteChar(*ptr, Font, color);
        }
        ptr++; // Move to next character in format string
    }

    va_end(args);
    // After printing, you may want to call ssd1306_UpdateScreen() in your main loop
    // or manually here if you want immediate display update.
}