#ifndef ST7735_H
#define ST7735_H

#include "main.h"

void ST7735_Init(void);

void ST7735_Fill(uint16_t color);

void ST7735_WriteString(uint16_t x,
                        uint16_t y,
                        const char *text,
                        uint16_t color,
                        uint8_t scale);

#endif
