/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tas5828.h
  * @brief   Header file for TAS5828 driver functions
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 Your Company/Name.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TAS5828_H
#define __TAS5828_H

/* Includes ------------------------------------------------------------------*/
#include "main.h" // 引入 HAL 库和必要的定义，如 I2C_HandleTypeDef

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
void set_tas5828_volume(uint32_t count);
void delay_ms(uint32_t ms);
void Error_Handler(void);
void tas5828_Initialize(void);


#endif /* __TAS5828_H */

/************************ (C) COPYRIGHT Your Company *****END OF FILE****/