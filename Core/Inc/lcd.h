#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "global.h"

#define LCD_I2C_ADDR_GROVE   (0x3E << 1)
#define LCD_I2C_ADDR_PCF8574 (0x27 << 1)

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print_string(const char *str);
void lcd_print_num(int num);
void lcd_update_screen(void);

#endif /* INC_LCD_H_ */
