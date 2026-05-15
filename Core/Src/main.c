/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 主程序文件
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "main.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "string.h"
#include "oled.h"
#include "stdio.h"
#include "tas5828.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void NewFunction(char message2[20], uint32_t count);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// 引用I2C句柄
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c3; // OLED使用I2C3
/* USER CODE END 0 */

/**
  * @brief  程序入口点
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  HAL_Delay(1000);
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_I2C3_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
  HAL_Delay(2);
  // 启动编码器
  HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
  // 设置编码器初始值
  __HAL_TIM_SET_COUNTER(&htim2, (uint32_t)-60);
  HAL_Delay(2);
  /* USER CODE BEGIN 2 */
  // 设置蓝牙启动引脚
  HAL_GPIO_WritePin(BT_START_GPIO_Port, BT_START_Pin, GPIO_PIN_SET);
  HAL_Delay(2);
  // 初始化TAS5828音频放大器
  tas5828_Initialize();
  /* USER CODE END 2 */

  int32_t count = -30; /* 音量值 */
  char message[20] = "" ;

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  int32_t last_count = -1; // 检测音量变化
  while (1)
  {
      /* 清空OLED显示缓冲 */
      OLED_NewFrame();

// 1. 获取硬件计数器的当前值
      uint32_t raw_count = __HAL_TIM_GET_COUNTER(&htim2); 

      // 2. 根据你的逻辑计算 count（假设你的编码器方向需要取反并右移）
      // 注意：为了方便边界回写，我们这里先计算一个临时的有符号值
      int32_t current_count = -(((int32_t)raw_count) >> 1);

      // 3. 边界检查与硬件同步 (解决“死区”问题的关键)
      if (current_count < 0) {
          count = 0;
          // 如果硬件计数器减过头了，强制重置硬件 CNT 为 0
          __HAL_TIM_SET_COUNTER(&htim2, 0); 
      } 
      else if (current_count > 100) {
          count = 100;
          // 如果硬件计数器加过头了，强制重置硬件 CNT 为对应的上限值
          // 这里的 -200 是因为你的逻辑里有 >> 1 (除以2) 和取反
          // 如果 raw_count 是 -200 (补码), 则 -((-200) >> 1) = 100
          __HAL_TIM_SET_COUNTER(&htim2, (uint32_t)-200); 
      } 
      else {
          count = current_count;
      }

      /* 检测音量变化并更新硬件 */
      if (count != last_count) {
          
          // 设置TAS5828音量
          set_tas5828_volume((uint32_t)count); 
          
          last_count = count;
            
          // 更新显示
          if (count == 0) {
              sprintf(message, "VOL: MUTE   ");
          } else {
              sprintf(message, "VOL: %ld    ", (long)count);
          }
      }

      /* 显示UI元素 */
      const uint8_t barX = 13;
      const uint8_t barY = 16;
      const uint8_t barHeight = 11;
      const uint8_t barMaxWidth = 128 - barX; // OLED总宽度128

      // 计算进度条宽度
      uint32_t drawWidth = count; 
      if(drawWidth > barMaxWidth) drawWidth = barMaxWidth;

      // 显示文本
      OLED_PrintString(barX, 0, message, &font16x16, OLED_COLOR_NORMAL);

      // 显示进度条
      OLED_DrawRectangle(barX, barY, 102, barHeight, OLED_COLOR_NORMAL); // 边框
      if (drawWidth > 0) {
          OLED_DrawFilledRectangle(barX + 1, barY + 1, (uint8_t)drawWidth, barHeight - 2, OLED_COLOR_NORMAL);
      }

      /* 刷新屏幕 */
      OLED_ShowFrame();
      
      // 延时以稳定显示
      HAL_Delay(5); 
      
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief 系统时钟配置
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** 配置主内部稳压器输出电压
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** 初始化RCC振荡器
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** 初始化CPU、AHB和APB总线时钟
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  错误处理函数
  * @retval None
  */

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

#ifdef USE_FULL_ASSERT
/**
  * @brief  断言失败处理函数
  * @param  file: 源文件名
  * @param  line: 断言失败行号
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */