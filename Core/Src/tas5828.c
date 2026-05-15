/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tas5828.c
  * @brief   TAS5828 driver functions
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 Your Company/Name.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "tas5828.h"
#include <stdint.h>

#define TAS5828_ADDR (0x60 << 1) // TAS5828 I2C地址
#define TAS5828_REG_DAC_GAIN 0x4C // DAC增益寄存器地址


/************************ (C) COPYRIGHT Your Company *****END OF FILE****/


/**
  * @brief  毫秒级延时函数
  * @param  ms: 延时毫秒数
  * @retval None
  */
void delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

extern I2C_HandleTypeDef hi2c1; // I2C1句柄

// TAS5828初始化函数
void tas5828_Initialize(void) {
    HAL_StatusTypeDef res;
    uint8_t data_buffer[10]; // 数据缓存
    delay_ms(1); // 上电延时

    // 写入初始化配置序列
    data_buffer[0] = 0x01;
    data_buffer[1] = 0x01;
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x02;
    data_buffer[1] = 0x40;
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x03;
    data_buffer[1] = 0x02;
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x33;
    data_buffer[1] = 0x02; // 设置寄存器0x33为0x02
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x4C;
    data_buffer[1] = 0x4C; // 设置DAC增益寄存器
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x54;
    data_buffer[1] = 0x20; // 设置寄存器0x54为0x20
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

    data_buffer[0] = 0x03;
    data_buffer[1] = 0x03; // 最终配置
    res = HAL_I2C_Master_Transmit(&hi2c1, TAS5828_ADDR, data_buffer, 2, HAL_MAX_DELAY);
    if (res != HAL_OK) {
        // 传输失败
        Error_Handler();
    }
    delay_ms(1);

}

// 设置TAS5828音量函数
void set_tas5828_volume(uint32_t count) {
    uint8_t reg_val;
    uint8_t data_buffer[2];
    
    // 将输入的音量值转换为寄存器值
    // 音量范围: -30dB (寄存器108) 到 +24dB (寄存器0)

    if (count == 0) {
        reg_val = 0xFF; // 静音模式
    } else {
        // 线性映射: count 1-100 对应寄存器值 108-0
        reg_val = (uint8_t)(108 - ((count - 1) * 108 / 99));
    }

    data_buffer[0] = 0x4C;    // DAC增益寄存器地址
    data_buffer[1] = reg_val; // 音量值

    HAL_I2C_Master_Transmit(&hi2c1, (0x60 << 1), data_buffer, 2, 100);
}

// 错误处理函数
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  //__disable_irq();

  /* USER CODE END Error_Handler_Debug */
}