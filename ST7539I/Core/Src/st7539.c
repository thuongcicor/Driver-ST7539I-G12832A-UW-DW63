/*
 * ST7539.c
 *
 *  Created on: Jan 21, 2026
 *      Author: ThuongNN
 */

#include "st7539.h"
#include "font32x32.h"
#include <string.h>

static uint8_t lcd_buffer[LCD_WIDTH * LCD_PAGES];

// --- Low-level I2C functions ---
void st7539_write_command(uint8_t cmd) {
//    uint8_t buf[2] = {0x00, cmd}; // Control=0x00 → command
    HAL_I2C_Master_Transmit(&hi2c1, ST7539_I2C_ADDR_CMD, &cmd, 1, HAL_MAX_DELAY);
}

void st7539_write_data(uint8_t data) {
//    uint8_t buf[2] = {0x40, data}; // Control=0x40 → data
    HAL_I2C_Master_Transmit(&hi2c1, ST7539_I2C_ADDR_DATA, &data, 1, HAL_MAX_DELAY);
}

// --- Initialization sequence ---
void st7539_init(void) {
    HAL_Delay(50);
    st7539_write_command(0xE2); // Software reset
    st7539_write_command(0xE9); // Bias set 1/7
    st7539_write_command(0xA0); // Set Frame Rate 76 fps

    st7539_write_command(0xC2); // MX = 1, MY = 0
    st7539_write_command(0xB0); // Set Page Address = 0
    st7539_write_command(0x00); // Set Column Address LSB
    st7539_write_command(0x10); // Set Column Address MSB

    st7539_write_command(0xC8); // Common output reverse
    st7539_write_command(0xA5); // Display all points ON
    HAL_Delay(1000);
    st7539_write_command(0xA4); // Display all points normal
    st7539_write_command(0xA6); // Normal display

    st7539_set_contrast(0xFF);  // Set Contrast

    st7539_write_command(0xAF); // Display ON
    st7539_clear();
}

// --- Contrast control ---
void st7539_set_contrast(uint8_t val) {
	uint8_t buf[3] = {0x00, 0x81, val}; // Control=0x00 → command

	HAL_I2C_Master_Transmit(&hi2c1, ST7539_I2C_ADDR_CMD, buf, 3, HAL_MAX_DELAY);
//    st7539_write_command(0x81); // Set contrast command
//    st7539_write_command(val);  // Contrast value
}

// --- Framebuffer pixel manipulation ---
void st7539_set_pixel(uint8_t x, uint8_t y, uint8_t color) {
    if (x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    uint16_t index = x + (y / 8) * LCD_WIDTH;
    if (color)
        lcd_buffer[index] |= (1 << (y % 8));
    else
        lcd_buffer[index] &= ~(1 << (y % 8));
}

// --- Push framebuffer to LCD ---
void st7539_update(void) {
    for (uint8_t page = 0; page < LCD_PAGES; page++) {
        st7539_write_command(0xB0 | page); // Set page address
        st7539_write_command(0x00);        // Column LSB
        st7539_write_command(0x10);        // Column MSB
        for (uint8_t col = 0; col < LCD_WIDTH; col++) {
            st7539_write_data(lcd_buffer[page * LCD_WIDTH + col]);
        }
    }
}

// --- Clear screen ---
void st7539_clear(void) {
    memset(lcd_buffer, 0x00, sizeof(lcd_buffer));
    st7539_update();
}

// --- Draw a 32x32 character ---
void st7539_draw_char32x32(uint8_t x, uint8_t y, char c) {
    int index = -1;
    if (c >= '0' && c <= '9') index = c - '0';
    else if (c >= 'A' && c <= 'F') index = 10 + (c - 'A');
    else if (c == ':') index = 16;
    if (index < 0) return;

    const uint8_t *bitmap = font32x32[index];
    for (uint8_t row = 0; row < 32; row++) {
        for (uint8_t col = 0; col < 32; col++) {
            // Each row has 4 bytes (32 bits)
            uint8_t byte = bitmap[row*4 + (col/8)];
            if (byte & (1 << (7 - (col % 8)))) {
                st7539_set_pixel(x + col, y + row, 1);
            } else {
                st7539_set_pixel(x + col, y + row, 0);
            }
        }
    }
}

// --- Draw a string of 32x32 characters ---
void st7539_draw_string32x32(uint8_t x, uint8_t y, const char *str) {
    while (*str) {
        st7539_draw_char32x32(x, y, *str++);
        x += 34; // 32 pixels wide + 2 spacing
        if (x > (LCD_WIDTH - 32)) break;
    }
}
