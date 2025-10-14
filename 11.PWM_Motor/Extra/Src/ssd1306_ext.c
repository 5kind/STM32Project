#include "ssd1306_ext.h"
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
                    // Floating point fix: Manually split the number into integer and fractional parts
                    double val = va_arg(args, double); // 'float' is promoted to 'double' in varargs

                    // --- 1. Separate Integer and Fractional parts ---
                    // Define precision (e.g., 2 decimal places)
                    const int precision = 2; 
                    const int multiplier = 100; // 10^precision (100 for 2 decimal places)
                    
                    // Handle negative numbers
                    if (val < 0) {
                        ssd1306_WriteChar('-', Font, color);
                        val = -val; // Work with positive value
                    }

                    long integer_part = (long)val;
                    // Calculate fractional part, round and cast to long
                    long fractional_part = (long)((val - integer_part) * multiplier + 0.5); 

                    // --- 2. Print Integer Part ---
                    // Use %ld or %d (depending on compiler support for long)
                    snprintf(temp_buffer, sizeof(temp_buffer), "%ld", integer_part); 
                    ssd1306_WriteString(temp_buffer, Font, color);
                    
                    // --- 3. Print Decimal Point ---
                    ssd1306_WriteChar('.', Font, color);
                    
                    // --- 4. Print Fractional Part (with zero padding) ---
                    // This ensures '1.05' prints correctly, not '1.5'
                    // Use "%0*ld" (pad with 0, width=precision)
                    snprintf(temp_buffer, sizeof(temp_buffer), "%0*ld", precision, fractional_part); 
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
