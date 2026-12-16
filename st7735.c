#include "st7735.h"

extern SPI_HandleTypeDef hspi1;

/* LCD connections */
#define LCD_CS_PORT   GPIOB
#define LCD_CS_PIN    GPIO_PIN_6

#define LCD_DC_PORT   GPIOA
#define LCD_DC_PIN    GPIO_PIN_8

#define LCD_RST_PORT  GPIOC
#define LCD_RST_PIN   GPIO_PIN_7

/* Send one command byte */
static void LCD_WriteCommand(uint8_t command) {
	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_RESET);

	HAL_SPI_Transmit(&hspi1, &command, 1, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
}

/* Send data bytes */
static void LCD_WriteData(uint8_t *data, uint16_t size) {
	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_SET);

	HAL_SPI_Transmit(&hspi1, data, size, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
}

/* Select the area of the display to write to */
static void LCD_SetAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
	uint8_t data[4];

	/* Green-tab offsets */
	x0 += 2;
	x1 += 2;
	y0 += 1;
	y1 += 1;

	/* Column address */
	LCD_WriteCommand(0x2A);

	data[0] = 0;
	data[1] = x0;
	data[2] = 0;
	data[3] = x1;

	LCD_WriteData(data, 4);

	/* Row address */
	LCD_WriteCommand(0x2B);

	data[0] = 0;
	data[1] = y0;
	data[2] = 0;
	data[3] = y1;

	LCD_WriteData(data, 4);

	/* Start memory write */
	LCD_WriteCommand(0x2C);
}

/* Initialize the 128x160 green-tab ST7735 */
void ST7735_Init(void) {
	uint8_t data;

	/* Hardware reset */
	HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET);
	HAL_Delay(20);

	HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET);
	HAL_Delay(120);

	/* Software reset */
	LCD_WriteCommand(0x01);
	HAL_Delay(150);

	/* Exit sleep mode */
	LCD_WriteCommand(0x11);
	HAL_Delay(150);

	/* 16-bit color mode */
	LCD_WriteCommand(0x3A);
	data = 0x05;
	LCD_WriteData(&data, 1);

	/* Display orientation and color order */
	LCD_WriteCommand(0x36);
	data = 0xC0;
	LCD_WriteData(&data, 1);

	/* Normal display mode */
	LCD_WriteCommand(0x13);
	HAL_Delay(10);

	/* Turn display on */
	LCD_WriteCommand(0x29);
	HAL_Delay(100);
}

/* Fill the entire 128x160 screen with one RGB565 color */
void ST7735_Fill(uint16_t color) {
	uint8_t pixel[2];

	pixel[0] = color >> 8;
	pixel[1] = color & 0xFF;

	LCD_SetAddressWindow(0, 0, 127, 159);

	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_SET);

	for (uint32_t i = 0; i < 128UL * 160UL; i++) {
		HAL_SPI_Transmit(&hspi1, pixel, 2, HAL_MAX_DELAY);
	}

	HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
}

/* Font characters use 5 columns and 7 rows */
static const uint8_t* LCD_GetGlyph(char character) {
	static const uint8_t blank[5] = { 0x00, 0x00, 0x00, 0x00, 0x00 };

	static const uint8_t A[5] = { 0x7E, 0x09, 0x09, 0x09, 0x7E };

	static const uint8_t C[5] = { 0x3E, 0x41, 0x41, 0x41, 0x22 };

	static const uint8_t D[5] = { 0x7F, 0x41, 0x41, 0x22, 0x1C };

	static const uint8_t E[5] = { 0x7F, 0x49, 0x49, 0x49, 0x41 };

	static const uint8_t G[5] = { 0x3E, 0x41, 0x49, 0x49, 0x7A };

	static const uint8_t H[5] = { 0x7F, 0x08, 0x08, 0x08, 0x7F };

	static const uint8_t I[5] = { 0x41, 0x41, 0x7F, 0x41, 0x41 };

	static const uint8_t J[5] = { 0x40, 0x40, 0x40, 0x40, 0x7F };

	static const uint8_t L[5] = { 0x7F, 0x40, 0x40, 0x40, 0x40 };

	static const uint8_t M[5] = { 0x7F, 0x02, 0x04, 0x02, 0x7F };

	static const uint8_t N[5] = { 0x7F, 0x06, 0x18, 0x60, 0x7F };

	static const uint8_t O[5] = { 0x3E, 0x41, 0x41, 0x41, 0x3E };

	static const uint8_t R[5] = { 0x7F, 0x09, 0x19, 0x29, 0x46 };

	static const uint8_t S[5] = { 0x46, 0x49, 0x49, 0x49, 0x31 };

	static const uint8_t T[5] = { 0x01, 0x01, 0x7F, 0x01, 0x01 };

	static const uint8_t U[5] = { 0x3F, 0x40, 0x40, 0x40, 0x3F };

	static const uint8_t W[5] = { 0x7F, 0x20, 0x18, 0x20, 0x7F };

	static const uint8_t SPACE[5] = { 0x00, 0x00, 0x00, 0x00, 0x00 };

	switch (character) {
	case 'A':
		return A;
	case 'C':
		return C;
	case 'D':
		return D;
	case 'E':
		return E;
	case 'G':
		return G;
	case 'H':
		return H;
	case 'I':
		return I;
	case 'J':
		return J;
	case 'L':
		return L;
	case 'M':
		return M;
	case 'N':
		return N;
	case 'O':
		return O;
	case 'R':
		return R;
	case 'S':
		return S;
	case 'T':
		return T;
	case 'U':
		return U;
	case 'W':
		return W;
	case ' ':
		return SPACE;
	default:
		return blank;
	}
}

/* Draw one pixel */
static void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color) {
	uint8_t pixel[2];

	pixel[0] = color >> 8;
	pixel[1] = color & 0xFF;

	LCD_SetAddressWindow(x, y, x, y);
	LCD_WriteData(pixel, 2);
}

/* Draw one character */
static void LCD_DrawChar(uint16_t x, uint16_t y, char character, uint16_t color,
		uint8_t scale) {
	const uint8_t *glyph = LCD_GetGlyph(character);

	for (uint8_t column = 0; column < 5; column++) {
		for (uint8_t row = 0; row < 7; row++) {
			if (glyph[column] & (1 << row)) {
				for (uint8_t dx = 0; dx < scale; dx++) {
					for (uint8_t dy = 0; dy < scale; dy++) {
						LCD_DrawPixel(x + column * scale + dx,
								y + row * scale + dy, color);
					}
				}
			}
		}
	}
}

/* Draw a text string */
void ST7735_WriteString(uint16_t x, uint16_t y, const char *text,
		uint16_t color, uint8_t scale) {
	while (*text != '\0') {
		LCD_DrawChar(x, y, *text, color, scale);

		x += 6 * scale;
		text++;
	}
}
