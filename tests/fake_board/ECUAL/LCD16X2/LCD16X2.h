#pragma once
#include <stdint.h>
#define LCD16X2_1 0
void LCD16X2_Init(uint8_t); void LCD16X2_Clear(uint8_t);
void LCD16X2_Set_Cursor(uint8_t, unsigned char, unsigned char);
void LCD16X2_Write_String(uint8_t, char *);
