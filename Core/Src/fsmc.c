/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : FSMC.c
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

/* Includes ------------------------------------------------------------------*/
#include "fsmc.h"
#include "cfont.h"
#include "stm32f4xx_ll_fsmc.h"
/* USER CODE BEGIN 0 */
uint16_t BRUSH_COLOR = BLACK;
uint16_t BACK_COLOR = WHITE;
uint16_t lcd_id = 0;
uint8_t dir_flag = 0;
uint16_t lcd_width = 0;
uint16_t lcd_height = 0;
uint16_t write_gramcmd = 0;
uint16_t setxcmd = 0;
uint16_t setycmd = 0;

static uint8_t s_fsmc_ready = 0;
/* USER CODE END 0 */

SRAM_HandleTypeDef hsram1;

/* FSMC initialization function */
void MX_FSMC_Init(void)
{
  /* USER CODE BEGIN FSMC_Init 0 */
  if (s_fsmc_ready)
  {
    return;
  }

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef ReadTiming = {0};
  FSMC_NORSRAM_TimingTypeDef WriteTiming = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM1 memory initialization sequence
  */
  hsram1.Instance = FSMC_NORSRAM_DEVICE;
  hsram1.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram1.Init */
  hsram1.Init.NSBank = FSMC_NORSRAM_BANK4;
  hsram1.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram1.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram1.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram1.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram1.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram1.Init.WrapMode = FSMC_WRAP_MODE_DISABLE;
  hsram1.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram1.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram1.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram1.Init.ExtendedMode = FSMC_EXTENDED_MODE_ENABLE;
  hsram1.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram1.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  hsram1.Init.PageSize = FSMC_PAGE_SIZE_NONE;
  hsram1.Init.ContinuousClock = FSMC_CONTINUOUS_CLOCK_SYNC_ASYNC;
  /* Read timing */
  ReadTiming.AddressSetupTime = 0x0F;
  ReadTiming.AddressHoldTime = 0;
  ReadTiming.DataSetupTime = 60;
  ReadTiming.BusTurnAroundDuration = 0;
  ReadTiming.CLKDivision = 0;
  ReadTiming.DataLatency = 0;
  ReadTiming.AccessMode = FSMC_ACCESS_MODE_A;
  /* Write timing */
  WriteTiming.AddressSetupTime = 9;
  WriteTiming.AddressHoldTime = 0;
  WriteTiming.DataSetupTime = 8;
  WriteTiming.BusTurnAroundDuration = 0;
  WriteTiming.CLKDivision = 0;
  WriteTiming.DataLatency = 0;
  WriteTiming.AccessMode = FSMC_ACCESS_MODE_A;

  if (HAL_SRAM_Init(&hsram1, &ReadTiming, &WriteTiming) != HAL_OK)
  {
    Error_Handler( );
  }
  HAL_Delay(50);
  s_fsmc_ready = 1;

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
}

static uint32_t FSMC_Initialized = 0;

static void HAL_FSMC_MspInit(void){
  /* USER CODE BEGIN FSMC_MspInit 0 */

  /* USER CODE END FSMC_MspInit 0 */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (FSMC_Initialized) {
    return;
  }
  FSMC_Initialized = 1;

  /* Peripheral clock enable */
  __HAL_RCC_FSMC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();

  /** FSMC GPIO Configuration
  PE7   ------> FSMC_D4
  PE8   ------> FSMC_D5
  PE9   ------> FSMC_D6
  PE10   ------> FSMC_D7
  PE11   ------> FSMC_D8
  PE12   ------> FSMC_D9
  PE13   ------> FSMC_D10
  PE14   ------> FSMC_D11
  PE15   ------> FSMC_D12
  PD8   ------> FSMC_D13
  PD9   ------> FSMC_D14
  PD10   ------> FSMC_D15
  PD14   ------> FSMC_D0
  PD15   ------> FSMC_D1
  PG2   ------> FSMC_A12
  PD0   ------> FSMC_D2
  PD1   ------> FSMC_D3
  PD4   ------> FSMC_NOE
  PD5   ------> FSMC_NWE
  PG12   ------> FSMC_NE4
  */
  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF12_FSMC;

  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14
                          |GPIO_PIN_15|GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4
                          |GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF12_FSMC;

  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF12_FSMC;

  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /* USER CODE BEGIN FSMC_MspInit 1 */

  /* USER CODE END FSMC_MspInit 1 */
}

void HAL_SRAM_MspInit(SRAM_HandleTypeDef* sramHandle){
  /* USER CODE BEGIN SRAM_MspInit 0 */

  /* USER CODE END SRAM_MspInit 0 */
  HAL_FSMC_MspInit();
  /* USER CODE BEGIN SRAM_MspInit 1 */

  /* USER CODE END SRAM_MspInit 1 */
}

static void lcdm_delay(uint8_t cycles)
{
  while (cycles--)
  {
    __NOP();
  }
}

void LCD_WriteReg(uint16_t LCD_Reg, uint16_t LCD_Value)
{
  LCD_CMD = LCD_Reg;
  LCD_DATA = LCD_Value;
}

uint16_t LCD_ReadReg(uint16_t LCD_Reg)
{
  LCD_CMD = LCD_Reg;
  lcdm_delay(5);
  return LCD_DATA;
}

void LCD_WriteGRAM(void)
{
  LCD_CMD = write_gramcmd;
}

void LCD_DisplayOn(void)
{
  LCD_CMD = 0x29;
}

void LCD_DisplayOff(void)
{
  LCD_CMD = 0x28;
}

void LCD_Open_Window(uint16_t X0, uint16_t Y0, uint16_t width, uint16_t height)
{
  width = X0 + width - 1U;
  height = Y0 + height - 1U;

  if ((dir_flag == 0U) && (lcd_id == 0x1963U))
  {
    X0 = lcd_width - width - X0;
    height = Y0 + height - 1U;
    LCD_CMD = setxcmd;
    LCD_DATA = X0 >> 8;
    LCD_DATA = X0 & 0xFFU;
    LCD_DATA = (X0 + width - 1U) >> 8;
    LCD_DATA = (X0 + width - 1U) & 0xFFU;
    LCD_CMD = setycmd;
    LCD_DATA = Y0 >> 8;
    LCD_DATA = Y0 & 0xFFU;
    LCD_DATA = height >> 8;
    LCD_DATA = height & 0xFFU;
  }
  else
  {
    LCD_CMD = setxcmd;
    LCD_DATA = X0 >> 8;
    LCD_DATA = X0 & 0xFFU;
    LCD_DATA = width >> 8;
    LCD_DATA = width & 0xFFU;
    LCD_CMD = setycmd;
    LCD_DATA = Y0 >> 8;
    LCD_DATA = Y0 & 0xFFU;
    LCD_DATA = height >> 8;
    LCD_DATA = height & 0xFFU;
  }
}

void Set_Scan_Direction(uint8_t direction)
{
  uint16_t regval = 0;
  uint16_t reg = 0x36;

  if (((dir_flag == 1U) && (lcd_id == 0x9341U)) || ((dir_flag == 0U) && (lcd_id == 0x1963U)))
  {
    switch (direction)
    {
      case 0: direction = 6; break;
      case 1: direction = 7; break;
      case 2: direction = 4; break;
      case 3: direction = 5; break;
      case 4: direction = 1; break;
      case 5: direction = 0; break;
      case 6: direction = 3; break;
      case 7: direction = 2; break;
      default: break;
    }
  }

  switch (direction)
  {
    case L2R_U2D: regval |= (0 << 7) | (0 << 6) | (0 << 5); break;
    case L2R_D2U: regval |= (1 << 7) | (0 << 6) | (0 << 5); break;
    case R2L_U2D: regval |= (0 << 7) | (1 << 6) | (0 << 5); break;
    case R2L_D2U: regval |= (1 << 7) | (1 << 6) | (0 << 5); break;
    case U2D_L2R: regval |= (0 << 7) | (0 << 6) | (1 << 5); break;
    case U2D_R2L: regval |= (0 << 7) | (1 << 6) | (1 << 5); break;
    case D2U_L2R: regval |= (1 << 7) | (0 << 6) | (1 << 5); break;
    case D2U_R2L: regval |= (1 << 7) | (1 << 6) | (1 << 5); break;
    default: break;
  }

  if (lcd_id == 0x9341U)
  {
    regval |= 0x08U;
  }
  LCD_WriteReg(reg, regval);
  LCD_Open_Window(0, 0, lcd_width, lcd_height);
}

void Set_Display_Mode(uint8_t mode)
{
  if (mode == 0U)
  {
    dir_flag = 0;
    if (lcd_id == 0x9341U)
    {
      write_gramcmd = 0x2C;
      setxcmd = 0x2A;
      setycmd = 0x2B;
      lcd_width = 240;
      lcd_height = 320;
    }
    else if (lcd_id == 0x1963U)
    {
      write_gramcmd = 0x2C;
      setxcmd = 0x2B;
      setycmd = 0x2A;
      lcd_width = 480;
      lcd_height = 800;
    }
  }
  else
  {
    dir_flag = 1;
    if (lcd_id == 0x9341U)
    {
      write_gramcmd = 0x2C;
      setxcmd = 0x2A;
      setycmd = 0x2B;
      lcd_width = 320;
      lcd_height = 240;
    }
    else if (lcd_id == 0x1963U)
    {
      write_gramcmd = 0x2C;
      setxcmd = 0x2A;
      setycmd = 0x2B;
      lcd_width = 800;
      lcd_height = 480;
    }
  }
  Set_Scan_Direction(L2R_U2D);
}

void LCD_SetCursor(uint16_t Xaddr, uint16_t Yaddr)
{
  if (lcd_id == 0x9341U)
  {
    LCD_CMD = setxcmd;
    LCD_DATA = Xaddr >> 8;
    LCD_DATA = Xaddr & 0xFFU;
    LCD_CMD = setycmd;
    LCD_DATA = Yaddr >> 8;
    LCD_DATA = Yaddr & 0xFFU;
  }
  else if (lcd_id == 0x1963U)
  {
    if (dir_flag == 0U)
    {
      Xaddr = lcd_width - 1U - Xaddr;
      LCD_CMD = setxcmd;
      LCD_DATA = 0;
      LCD_DATA = 0;
      LCD_DATA = Xaddr >> 8;
      LCD_DATA = Xaddr & 0xFFU;
    }
    else
    {
      LCD_CMD = setxcmd;
      LCD_DATA = Xaddr >> 8;
      LCD_DATA = Xaddr & 0xFFU;
      LCD_DATA = (lcd_width - 1U) >> 8;
      LCD_DATA = (lcd_width - 1U) & 0xFFU;
    }
    LCD_CMD = setycmd;
    LCD_DATA = Yaddr >> 8;
    LCD_DATA = Yaddr & 0xFFU;
    LCD_DATA = (lcd_height - 1U) >> 8;
    LCD_DATA = (lcd_height - 1U) & 0xFFU;
  }
}

uint16_t LCD_GetPoint(uint16_t x, uint16_t y)
{
  uint16_t r = 0;
  uint16_t g = 0;
  uint16_t b = 0;

  LCD_SetCursor(x, y);
  LCD_CMD = 0x2E;
  r = LCD_DATA;

  if (lcd_id == 0x1963U)
  {
    return r;
  }

  lcdm_delay(2);
  b = LCD_DATA;
  g = r & 0xFFU;
  g <<= 8;
  return (uint16_t)(((r >> 11) << 11) | ((g >> 10) << 5) | (b >> 11));
}

void LCD_DrawPoint(uint16_t x, uint16_t y)
{
  LCD_SetCursor(x, y);
  LCD_WriteGRAM();
  LCD_DATA = BRUSH_COLOR;
}

void LCD_Color_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
  LCD_DrawPoint(x, y);
  LCD_CMD = write_gramcmd;
  LCD_DATA = color;
}

void Ssd1963_Set_BackLight(uint8_t BL_value)
{
  LCD_CMD = 0xBE;
  LCD_DATA = 0x05;
  LCD_DATA = BL_value;
  LCD_DATA = 0x01;
  LCD_DATA = 0xFF;
  LCD_DATA = 0x00;
  LCD_DATA = 0x00;
}

void LCD_Clear(uint16_t color)
{
  uint32_t i;
  uint32_t total = (uint32_t)lcd_width * (uint32_t)lcd_height;

  LCD_SetCursor(0x00, 0x00);
  LCD_WriteGRAM();
  for (i = 0; i < total; i++)
  {
    LCD_DATA = color;
  }
}

static uint16_t ILI9341_Read_id(void)
{
  uint16_t id;

  LCD_CMD = 0xD3;
  id = LCD_DATA;
  id = LCD_DATA;
  id = LCD_DATA;
  id <<= 8;
  id |= LCD_DATA;
  return id;
}

static uint16_t SSD1963_Read_id(void)
{
  uint16_t id;

  LCD_CMD = 0xA1;
  id = LCD_DATA;
  id = LCD_DATA;
  id <<= 8;
  id |= LCD_DATA;
  return id;
}

void LCD_Init(void)
{
  GPIO_InitTypeDef GPIO_Initure = {0};

  __HAL_RCC_GPIOF_CLK_ENABLE();
  GPIO_Initure.Pin = LCD_BACK_Pin;
  GPIO_Initure.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_Initure.Pull = GPIO_PULLUP;
  GPIO_Initure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(LCD_BACK_GPIO_Port, &GPIO_Initure);
  HAL_GPIO_WritePin(LCD_BACK_GPIO_Port, LCD_BACK_Pin, GPIO_PIN_RESET);

  if (s_fsmc_ready == 0U)
  {
    MX_FSMC_Init();
  }

  lcd_id = ILI9341_Read_id();
  if (lcd_id != 0x9341U)
  {
    lcd_id = SSD1963_Read_id();
    if (lcd_id == 0x5761U)
    {
      lcd_id = 0x1963U;
    }
  }

  if (lcd_id == 0x9341U)
  {
    FSMC_Bank1E->BWTR[6] &= ~(0xFU << 0);
    FSMC_Bank1E->BWTR[6] &= ~(0xFU << 8);
    FSMC_Bank1E->BWTR[6] |= (3U << 0);
    FSMC_Bank1E->BWTR[6] |= (2U << 8);

    LCD_CMD = 0xCF;
    LCD_DATA = 0x00;
    LCD_DATA = 0xC1;
    LCD_DATA = 0x30;
    LCD_CMD = 0xED;
    LCD_DATA = 0x64;
    LCD_DATA = 0x03;
    LCD_DATA = 0x12;
    LCD_DATA = 0x81;
    LCD_CMD = 0xE8;
    LCD_DATA = 0x85;
    LCD_DATA = 0x10;
    LCD_DATA = 0x7A;
    LCD_CMD = 0xCB;
    LCD_DATA = 0x39;
    LCD_DATA = 0x2C;
    LCD_DATA = 0x00;
    LCD_DATA = 0x34;
    LCD_DATA = 0x02;
    LCD_CMD = 0xF7;
    LCD_DATA = 0x20;
    LCD_CMD = 0xEA;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_CMD = 0xC0;
    LCD_DATA = 0x1B;
    LCD_CMD = 0xC1;
    LCD_DATA = 0x01;
    LCD_CMD = 0xC5;
    LCD_DATA = 0x30;
    LCD_DATA = 0x30;
    LCD_CMD = 0xC7;
    LCD_DATA = 0xB7;
    LCD_CMD = 0x36;
    LCD_DATA = 0x48;
    LCD_CMD = 0x3A;
    LCD_DATA = 0x55;
    LCD_CMD = 0xB1;
    LCD_DATA = 0x00;
    LCD_DATA = 0x1A;
    LCD_CMD = 0xB6;
    LCD_DATA = 0x0A;
    LCD_DATA = 0xA2;
    LCD_CMD = 0xF2;
    LCD_DATA = 0x00;
    LCD_CMD = 0x26;
    LCD_DATA = 0x01;
    LCD_CMD = 0xE0;
    LCD_DATA = 0x0F;
    LCD_DATA = 0x2A;
    LCD_DATA = 0x28;
    LCD_DATA = 0x08;
    LCD_DATA = 0x0E;
    LCD_DATA = 0x08;
    LCD_DATA = 0x54;
    LCD_DATA = 0xA9;
    LCD_DATA = 0x43;
    LCD_DATA = 0x0A;
    LCD_DATA = 0x0F;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_CMD = 0xE1;
    LCD_DATA = 0x00;
    LCD_DATA = 0x15;
    LCD_DATA = 0x17;
    LCD_DATA = 0x07;
    LCD_DATA = 0x11;
    LCD_DATA = 0x06;
    LCD_DATA = 0x2B;
    LCD_DATA = 0x56;
    LCD_DATA = 0x3C;
    LCD_DATA = 0x05;
    LCD_DATA = 0x10;
    LCD_DATA = 0x0F;
    LCD_DATA = 0x3F;
    LCD_DATA = 0x3F;
    LCD_DATA = 0x0F;
    LCD_CMD = 0x2B;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x01;
    LCD_DATA = 0x3F;
    LCD_CMD = 0x2A;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0xEF;
    LCD_CMD = 0x11;
    HAL_Delay(120);
    LCD_CMD = 0x29;
    HAL_GPIO_WritePin(LCD_BACK_GPIO_Port, LCD_BACK_Pin, GPIO_PIN_SET);
  }
  else if (lcd_id == 0x1963U)
  {
    LCD_CMD = 0xE2;
    LCD_DATA = 0x1D;
    LCD_DATA = 0x02;
    LCD_DATA = 0x04;
    HAL_Delay(100);

    LCD_CMD = 0xE0;
    LCD_DATA = 0x01;
    HAL_Delay(10);

    LCD_CMD = 0xE0;
    LCD_DATA = 0x03;
    HAL_Delay(120);

    LCD_CMD = 0x01;
    HAL_Delay(10);

    LCD_CMD = 0xE6;
    LCD_DATA = 0x2F;
    LCD_DATA = 0xFF;
    LCD_DATA = 0xFF;

    LCD_CMD = 0xB0;
    LCD_DATA = 0x20;
    LCD_DATA = 0x00;
    LCD_DATA = (800 - 1) >> 8;
    LCD_DATA = (800 - 1) & 0xFF;
    LCD_DATA = (480 - 1) >> 8;
    LCD_DATA = (480 - 1) & 0xFF;
    LCD_DATA = 0x00;

    LCD_CMD = 0xB4;
    LCD_DATA = (800 + 46 + 210 - 1) >> 8;
    LCD_DATA = (800 + 46 + 210 - 1) & 0xFF;
    LCD_DATA = 46 >> 8;
    LCD_DATA = 46 & 0xFF;
    LCD_DATA = 0;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;

    LCD_CMD = 0xB6;
    LCD_DATA = (480 + 23 + 22 - 1) >> 8;
    LCD_DATA = (480 + 23 + 22 - 1) & 0xFF;
    LCD_DATA = 23 >> 8;
    LCD_DATA = 23 & 0xFF;
    LCD_DATA = 21;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;

    LCD_CMD = 0xF0;
    LCD_DATA = 0x03;
    LCD_CMD = 0x29;
    LCD_CMD = 0xD0;
    LCD_DATA = 0x00;

    LCD_CMD = 0xBE;
    LCD_DATA = 0x05;
    LCD_DATA = 0xFE;
    LCD_DATA = 0x01;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;
    LCD_DATA = 0x00;

    LCD_CMD = 0xB8;
    LCD_DATA = 0x03;
    LCD_DATA = 0x01;
    LCD_CMD = 0xBA;
    LCD_DATA = 0x01;
    Ssd1963_Set_BackLight(255);
  }

  Set_Display_Mode(0);
  LCD_Clear(WHITE);
}

void LCD_Fill_onecolor(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color)
{
  uint16_t i;
  uint16_t j;
  uint16_t nlen = ex - sx + 1U;

  for (i = sy; i <= ey; i++)
  {
    LCD_SetCursor(sx, i);
    LCD_WriteGRAM();
    for (j = 0; j < nlen; j++)
    {
      LCD_DATA = color;
    }
  }
}

void LCD_Draw_Picture(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *color)
{
  uint16_t height = ey - sy + 1U;
  uint16_t width = ex - sx + 1U;
  uint16_t i;
  uint16_t j;

  for (i = 0; i < height; i++)
  {
    LCD_SetCursor(sx, sy + i);
    LCD_WriteGRAM();
    for (j = 0; j < width; j++)
    {
      LCD_DATA = color[i * height + j];
    }
  }
}

void LCD_DisplayChar(uint16_t x, uint16_t y, uint8_t word, uint8_t size)
{
  uint8_t bytenum;
  uint8_t bytedata;
  uint8_t a;
  uint8_t b;
  uint16_t xmid = x;

  if (size == 12)
  {
    bytenum = 12;
  }
  else if (size == 16)
  {
    bytenum = 16;
  }
  else if (size == 24)
  {
    bytenum = 48;
  }
  else
  {
    return;
  }

  word = (uint8_t)(word - ' ');
  for (b = 0; b < bytenum; b++)
  {
    if (size == 12)
    {
      bytedata = char_1206[word][b];
    }
    else if (size == 16)
    {
      bytedata = char_1608[word][b];
    }
    else
    {
      bytedata = char_2412[word][b];
    }

    for (a = 0; a < 8; a++)
    {
      if (bytedata & 0x01U)
      {
        LCD_Color_DrawPoint(x, y, BRUSH_COLOR);
      }
      else
      {
        LCD_Color_DrawPoint(x, y, BACK_COLOR);
      }
      bytedata >>= 1;
      x++;
      if ((x - xmid) == (size / 2U))
      {
        x = xmid;
        y++;
        break;
      }
    }
  }
}

void LCD_DisplayString(uint16_t x, uint16_t y, uint8_t size, uint8_t *p)
{
  while ((*p >= ' ') && (*p <= '~'))
  {
    LCD_DisplayChar(x, y, *p, size);
    x += size / 2U;
    if (x >= lcd_width)
    {
      break;
    }
    p++;
  }
}

void LCD_DisplayString_color(uint16_t x, uint16_t y, uint8_t size, uint8_t *p, uint16_t brushcolor, uint16_t backcolor)
{
  uint16_t brush = BRUSH_COLOR;
  uint16_t back = BACK_COLOR;

  BRUSH_COLOR = brushcolor;
  BACK_COLOR = backcolor;
  LCD_DisplayString(x, y, size, p);
  BRUSH_COLOR = brush;
  BACK_COLOR = back;
}

static uint32_t Counter_Power(uint8_t a, uint8_t n)
{
  uint32_t mid = 1;
  while (n--)
  {
    mid *= a;
  }
  return mid;
}

void LCD_DisplayNum(uint16_t x, uint16_t y, uint32_t value, uint8_t len, uint8_t size, uint8_t mode)
{
  uint8_t t;
  uint8_t numtemp;
  uint8_t value_num = 0;
  uint32_t value_mid = value;

  while (value_mid > 0U)
  {
    value_mid /= 10U;
    value_num++;
  }

  if (value_num > len)
  {
    LCD_DisplayString(x, y, size, (uint8_t *)"ERROR");
    return;
  }

  for (t = 0; t < len; t++)
  {
    if (t < (len - value_num))
    {
      if (mode)
      {
        LCD_DisplayChar(x + (size / 2U) * t, y, '0', size);
      }
      else
      {
        LCD_DisplayChar(x + (size / 2U) * t, y, ' ', size);
      }
    }
    else
    {
      numtemp = (uint8_t)((value / Counter_Power(10, len - t - 1U)) % 10U);
      LCD_DisplayChar(x + (size / 2U) * t, y, (uint8_t)(numtemp + '0'), size);
    }
  }
}

void LCD_DisplayNum_color(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint8_t mode, uint16_t brushcolor, uint16_t backcolor)
{
  uint16_t brush = BRUSH_COLOR;
  uint16_t back = BACK_COLOR;

  BRUSH_COLOR = brushcolor;
  BACK_COLOR = backcolor;
  LCD_DisplayNum(x, y, num, len, size, mode);
  BRUSH_COLOR = brush;
  BACK_COLOR = back;
}
static uint32_t FSMC_DeInitialized = 0;

static void HAL_FSMC_MspDeInit(void){
  /* USER CODE BEGIN FSMC_MspDeInit 0 */

  /* USER CODE END FSMC_MspDeInit 0 */
  if (FSMC_DeInitialized) {
    return;
  }
  FSMC_DeInitialized = 1;
  /* Peripheral clock enable */
  __HAL_RCC_FSMC_CLK_DISABLE();

  /** FSMC GPIO Configuration
  PE7   ------> FSMC_D4
  PE8   ------> FSMC_D5
  PE9   ------> FSMC_D6
  PE10   ------> FSMC_D7
  PE11   ------> FSMC_D8
  PE12   ------> FSMC_D9
  PE13   ------> FSMC_D10
  PE14   ------> FSMC_D11
  PE15   ------> FSMC_D12
  PD8   ------> FSMC_D13
  PD9   ------> FSMC_D14
  PD10   ------> FSMC_D15
  PD14   ------> FSMC_D0
  PD15   ------> FSMC_D1
  PG2   ------> FSMC_A12
  PD0   ------> FSMC_D2
  PD1   ------> FSMC_D3
  PD4   ------> FSMC_NOE
  PD5   ------> FSMC_NWE
  PG12   ------> FSMC_NE4
  */

  HAL_GPIO_DeInit(GPIOE, GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15);

  HAL_GPIO_DeInit(GPIOD, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14
                          |GPIO_PIN_15|GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4
                          |GPIO_PIN_5);

  HAL_GPIO_DeInit(GPIOG, GPIO_PIN_2|GPIO_PIN_12);

  /* USER CODE BEGIN FSMC_MspDeInit 1 */

  /* USER CODE END FSMC_MspDeInit 1 */
}

void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef* sramHandle){
  /* USER CODE BEGIN SRAM_MspDeInit 0 */

  /* USER CODE END SRAM_MspDeInit 0 */
  HAL_FSMC_MspDeInit();
  /* USER CODE BEGIN SRAM_MspDeInit 1 */

  /* USER CODE END SRAM_MspDeInit 1 */
}
/**
  * @}
  */

/**
  * @}
  */
