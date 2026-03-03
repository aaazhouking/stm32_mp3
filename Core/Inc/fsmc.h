/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : FSMC.h
  * Description        : This file provides code for the configuration
  *                      of the FSMC peripheral.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FSMC_H
#define __FSMC_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */
extern SRAM_HandleTypeDef hsram1;

/* USER CODE BEGIN Private defines */

#define LCD_BACK_GPIO_Port GPIOF
#define LCD_BACK_Pin       GPIO_PIN_10

#define LCD_CMD_ADDRESS    (0x6C000000UL | 0x00001FFEU)
#define LCD_DATA_ADDRESS   (0x6C000000UL | 0x00002000UL)

#define LCD_CMD            (*(__IO uint16_t *)(LCD_CMD_ADDRESS))
#define LCD_DATA           (*(__IO uint16_t *)(LCD_DATA_ADDRESS))

#define L2R_U2D 0U
#define L2R_D2U 1U
#define R2L_U2D 2U
#define R2L_D2U 3U
#define U2D_L2R 4U
#define U2D_R2L 5U
#define D2U_L2R 6U
#define D2U_R2L 7U

#define WHITE   0xFFFFU
#define BLACK   0x0000U
#define RED     0xF800U
#define GREEN   0x07E0U
#define BLUE    0x001FU
#define BRED    0xF81FU
#define GRED    0xFFE0U
#define GBLUE   0x07FFU
#define BROWN   0xBC40U
#define BRRED   0xFC07U
#define GRAY    0x8430U
#define MAGENTA 0xF81FU
#define CYAN    0x7FFFU
#define YELLOW  0xFFE0U

extern uint16_t lcd_id;
extern uint8_t dir_flag;
extern uint16_t lcd_width;
extern uint16_t lcd_height;
extern uint16_t write_gramcmd;
extern uint16_t setxcmd;
extern uint16_t setycmd;
extern uint16_t BRUSH_COLOR;
extern uint16_t BACK_COLOR;
/* USER CODE END Private defines */

void MX_FSMC_Init(void);
void HAL_SRAM_MspInit(SRAM_HandleTypeDef* hsram);
void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef* hsram);

/* USER CODE BEGIN Prototypes */
void LCD_WriteReg(uint16_t LCD_Reg, uint16_t LCD_Value);
uint16_t LCD_ReadReg(uint16_t LCD_Reg);
void LCD_WriteGRAM(void);
void LCD_Init(void);
void LCD_DisplayOn(void);
void LCD_DisplayOff(void);
void LCD_Clear(uint16_t color);
void LCD_SetCursor(uint16_t xpos, uint16_t ypos);
void LCD_DrawPoint(uint16_t x, uint16_t y);
void LCD_Color_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
uint16_t LCD_GetPoint(uint16_t x, uint16_t y);
void LCD_Open_Window(uint16_t X0, uint16_t Y0, uint16_t width, uint16_t height);
void Set_Scan_Direction(uint8_t direction);
void Set_Display_Mode(uint8_t mode);
void LCD_Fill_onecolor(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color);
void LCD_Draw_Picture(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *color);
void LCD_DisplayChar(uint16_t x, uint16_t y, uint8_t word, uint8_t size);
void LCD_DisplayString(uint16_t x, uint16_t y, uint8_t size, uint8_t *p);
void LCD_DisplayString_color(uint16_t x, uint16_t y, uint8_t size, uint8_t *p, uint16_t brushcolor, uint16_t backcolor);
void LCD_DisplayNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode);
void LCD_DisplayNum_color(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t brushcolor, uint16_t backcolor);
void Ssd1963_Set_BackLight(uint8_t value);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__FSMC_H */

/**
  * @}
  */

/**
  * @}
  */
