/*
 * st7593.h
 *
 *  Created on: Jan 21, 2026
 *      Author: ThuongNN
 */

#ifndef INC_ST7539_H_
#define INC_ST7539_H_

#include "stm32f4xx_hal.h"   // Adjust for your STM32 family

#define ST7539_I2C_ADDR_CMD  (0x3E << 1)
#define ST7539_I2C_ADDR_DATA (0x3F << 1)

extern I2C_HandleTypeDef hi2c1;

#define LCD_WIDTH   128
#define LCD_HEIGHT  32
#define LCD_PAGES   (LCD_HEIGHT / 8)

void st7539_init(void);
void st7539_write_command(uint8_t cmd);
void st7539_write_data(uint8_t data);
void st7539_set_contrast(uint8_t val);
void st7539_set_pixel(uint8_t x, uint8_t y, uint8_t color);
void st7539_update(void);
void st7539_clear(void);

// Large font rendering
void st7539_draw_char32x32(uint8_t x, uint8_t y, char c);
void st7539_draw_string32x32(uint8_t x, uint8_t y, const char *str);


#endif /* INC_ST7593_H_ */
