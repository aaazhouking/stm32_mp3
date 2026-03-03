/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file   fatfs.c
  * @brief  Code for fatfs applications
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
#include "fatfs.h"
#include "fsmc.h"
uint8_t retSD;    /* Return value for SD */
char SDPath[4];   /* SD logical drive path */
FATFS SDFatFS;    /* File system object for SD logical drive */
FIL SDFile;       /* File object for SD */



/* USER CODE BEGIN Variables */
static uint8_t *FatFsStatusText(FRESULT result)
{
  switch (result)
  {
    case FR_OK: return (uint8_t *)"OK";
    case FR_NO_FILE: return (uint8_t *)"NO FILE";
    case FR_NO_PATH: return (uint8_t *)"NO PATH";
    case FR_INVALID_NAME: return (uint8_t *)"BAD NAME";
    case FR_DISK_ERR: return (uint8_t *)"DISK ERR";
    case FR_NOT_READY: return (uint8_t *)"NOT READY";
    case FR_WRITE_PROTECTED: return (uint8_t *)"PROTECTED";
    default: return (uint8_t *)"ERR";
  }
}

static void LCD_ShowStepStatus(uint16_t y, const char *step, FRESULT status)
{
  LCD_DisplayString(10, y, 16, (uint8_t *)step);
  LCD_DisplayString(130, y, 16, FatFsStatusText(status));
}
/* USER CODE END Variables */

void MX_FATFS_Init(void)
{
  /*## FatFS: Link the SD driver ###########################*/
  retSD = FATFS_LinkDriver(&SD_Driver, SDPath);

  /* USER CODE BEGIN Init */
  /* additional user code for init */
  FRESULT fre;
  UINT bytes_read = 0;
  char buf[64] = {0};

  fre = f_mount(&SDFatFS, SDPath, 1);
  LCD_ShowStepStatus(20, "MOUNT:", fre);
  if (fre != FR_OK)
  {
    return;
  }

  fre = f_open(&SDFile, "a.txt", FA_READ);
  LCD_ShowStepStatus(40, "OPEN:", fre);
  if (fre != FR_OK)
  {
    return;
  }

  fre = f_read(&SDFile, buf, sizeof(buf) - 1U, &bytes_read);
  LCD_ShowStepStatus(60, "READ:", fre);
  if (fre == FR_OK)
  {
    buf[bytes_read] = '\0';
    LCD_DisplayString(10, 90, 16, (uint8_t *)"DATA:");
    LCD_DisplayString(10, 110, 16, (uint8_t *)buf);
  }

  f_close(&SDFile);

  /* USER CODE END Init */
}

/**
  * @brief  Gets Time from RTC
  * @param  None
  * @retval Time in DWORD
  */
DWORD get_fattime(void)
{
  /* USER CODE BEGIN get_fattime */
  return 0;
  /* USER CODE END get_fattime */
}

/* USER CODE BEGIN Application */

/* USER CODE END Application */
